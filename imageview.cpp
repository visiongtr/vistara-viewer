#include "imageview.h"

#include <QWheelEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPainter>
#include <algorithm>
#include <cmath>

ImageView::ImageView(QWidget* parent)
    : QGraphicsView(parent)
{
    setScene(&m_scene);
    m_item = m_scene.addPixmap(QPixmap());

    setRenderHint(QPainter::SmoothPixmapTransform, true);
    setDragMode(QGraphicsView::ScrollHandDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorViewCenter);

    setFocusPolicy(Qt::StrongFocus);
}

void ImageView::setImage(const QPixmap& pm)
{
    m_item->setPixmap(pm);
    m_scene.setSceneRect(pm.rect());

    setMode(ZoomMode::Fit);
    fitToWindow();
}

void ImageView::resizeEvent(QResizeEvent* e)
{
    QGraphicsView::resizeEvent(e);
    if (m_mode == ZoomMode::Fit)
        fitToWindow();
}

void ImageView::fitToWindow()
{
    if (m_item->pixmap().isNull())
        return;

    resetTransform();
    m_scale = 1.0;

    fitInView(m_item, Qt::KeepAspectRatio);
    m_scale = transform().m11(); // uniform scale
    updateZoomSignal();
}

void ImageView::actualSize()
{
    if (m_item->pixmap().isNull())
        return;

    resetTransform();
    m_scale = 1.0;
    scale(1.0, 1.0);
    updateZoomSignal();
}

void ImageView::setCustomZoom(double scaleFactor)
{
    if (m_item->pixmap().isNull())
        return;

    scaleFactor = std::clamp(scaleFactor, 0.02, 32.0);
    resetTransform();
    m_scale = scaleFactor;
    scale(m_scale, m_scale);
    updateZoomSignal();
}

void ImageView::wheelEvent(QWheelEvent* e)
{
    if (m_item->pixmap().isNull()) {
        QGraphicsView::wheelEvent(e);
        return;
    }

    // Shift+wheel = normal scroll (no zoom)
    if (e->modifiers() & Qt::ShiftModifier) {
        QGraphicsView::wheelEvent(e);
        return;
    }

    const bool fine = (e->modifiers() & Qt::ControlModifier);
    const double base = fine ? 1.05 : 1.12;

    const double step = (e->angleDelta().y() > 0) ? base : (1.0 / base);
    const double newScale = std::clamp(m_scale * step, 0.02, 32.0);

    setMode(ZoomMode::Custom);
    m_scale = newScale;

    // relative scaling keeps AnchorUnderMouse behavior
    scale(step, step);
    updateZoomSignal();
    e->accept();
}

void ImageView::mouseDoubleClickEvent(QMouseEvent* e)
{
    if (e->button() == Qt::LeftButton) {
        emit requestToggleFullscreen();
        e->accept();
        return;
    }
    QGraphicsView::mouseDoubleClickEvent(e);
}

void ImageView::mousePressEvent(QMouseEvent* e)
{
    if (e->button() == Qt::BackButton) {
        emit requestPrev();
        e->accept();
        return;
    }
    if (e->button() == Qt::ForwardButton) {
        emit requestNext();
        e->accept();
        return;
    }

    QGraphicsView::mousePressEvent(e);
}

void ImageView::keyPressEvent(QKeyEvent* e)
{
    switch (e->key()) {
        // Navigation
        case Qt::Key_Right:
        case Qt::Key_Down:
        case Qt::Key_PageDown:
        case Qt::Key_Space:
            emit requestNext();
            e->accept();
            return;

        case Qt::Key_Left:
        case Qt::Key_Up:
        case Qt::Key_PageUp:
        case Qt::Key_Backspace:
            emit requestPrev();
            e->accept();
            return;

        // Fit / actual size
        case Qt::Key_F:
            setMode(ZoomMode::Fit);
            fitToWindow();
            e->accept();
            return;

        case Qt::Key_1:
            setMode(ZoomMode::Actual100);
            actualSize();
            e->accept();
            return;

        // Fullscreen toggle
        case Qt::Key_F11:
        case Qt::Key_Escape:
            emit requestToggleFullscreen();
            e->accept();
            return;
    }

    QGraphicsView::keyPressEvent(e);
}

void ImageView::updateZoomSignal()
{
    const int pct = static_cast<int>(std::lround(m_scale * 100.0));
    emit zoomPercentChanged(pct);
}
