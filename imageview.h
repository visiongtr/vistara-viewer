#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>

class ImageView : public QGraphicsView
{
    Q_OBJECT
public:
    enum class ZoomMode { Fit, Actual100, Custom };

    explicit ImageView(QWidget *parent = nullptr);

    void setImage(const QPixmap &pm);
    void fitToWindow();
    void actualSize();
    void setCustomZoom(double scale); // 1.0 = 100%

    double currentScale() const { return m_scale; }
    ZoomMode zoomMode() const { return m_mode; }

signals:
    void requestNext();
    void requestPrev();
    void zoomPercentChanged(int percent);
    void requestToggleFullscreen();

protected:
    void resizeEvent(QResizeEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    void setMode(ZoomMode mode) { m_mode = mode; }
    void updateZoomSignal();

    QGraphicsScene          m_scene;
    QGraphicsPixmapItem    *m_item = nullptr;

    ZoomMode m_mode  = ZoomMode::Fit;
    double   m_scale = 1.0;
};
