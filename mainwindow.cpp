#include "mainwindow.h"
#include "imageview.h"

#include <QFileDialog>
#include <QFileInfo>
#include <QDir>
#include <QImageReader>
#include <QToolBar>
#include <QAction>
#include <QStatusBar>
#include <QPixmap>
#include <QScreen>
#include <QGuiApplication>
#include <QTimer>


MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    m_view = new ImageView(this);
    setCentralWidget(m_view);

    connect(m_view, &ImageView::requestNext,
            this, &MainWindow::nextImage);
    connect(m_view, &ImageView::requestPrev,
            this, &MainWindow::prevImage);
    connect(m_view, &ImageView::zoomPercentChanged,
            this, [this](int pct){
                m_zoomPct = pct;
                updateStatus();
            });
    connect(m_view, &ImageView::requestToggleFullscreen,
            this, &MainWindow::toggleFullscreen);

    // Toolbar (minimal)
    m_toolbar = addToolBar(QStringLiteral("Main"));
    m_toolbar->setMovable(false);

    QAction* actOpen = m_toolbar->addAction(QStringLiteral("Open"));
    connect(actOpen, &QAction::triggered,
            this, &MainWindow::openDialog);

    QAction* actPrev = m_toolbar->addAction(QStringLiteral("Prev"));
    connect(actPrev, &QAction::triggered,
            this, &MainWindow::prevImage);

    QAction* actNext = m_toolbar->addAction(QStringLiteral("Next"));
    connect(actNext, &QAction::triggered,
            this, &MainWindow::nextImage);

    QAction* actFit = m_toolbar->addAction(QStringLiteral("Fit"));
    connect(actFit, &QAction::triggered,
            m_view, &ImageView::fitToWindow);

    statusBar()->showMessage(QStringLiteral("Ready"));
    setWindowTitle(QStringLiteral("Vistara"));

    // Give it a sane size
    resize(1100, 800);

    // Force it onto the primary screen, centered
    if (auto screen = QGuiApplication::primaryScreen()) {
        const QRect screenGeom = screen->availableGeometry();
        const QPoint center = screenGeom.center();
        move(center.x() - width() / 2,
             center.y() - height() / 2);
    }

    // Make sure it actually appears and comes to front
    QTimer::singleShot(0, this, [this]{
        this->show();
        this->raise();
        this->activateWindow();
        m_view->setFocus();
    });
}


void MainWindow::openDialog()
{
    const QString path = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("Open image"),
        QString(),
        QStringLiteral("Images (*.png *.jpg *.jpeg *.bmp *.gif *.webp *.tif *.tiff)")
    );

    if (!path.isEmpty())
        openFile(path);
}

QStringList MainWindow::buildImageList(const QString& currentFilePath) const
{
    const QFileInfo fi(currentFilePath);
    const QDir dir(fi.absolutePath());

    const QStringList filters = {
        QStringLiteral("*.jpg"),
        QStringLiteral("*.jpeg"),
        QStringLiteral("*.png"),
        QStringLiteral("*.bmp"),
        QStringLiteral("*.gif"),
        QStringLiteral("*.webp"),
        QStringLiteral("*.tif"),
        QStringLiteral("*.tiff")
    };

    const QFileInfoList infos = dir.entryInfoList(
        filters,
        QDir::Files | QDir::Readable,
        QDir::Name | QDir::IgnoreCase
    );

    QStringList out;
    out.reserve(infos.size());
    for (const auto &f : infos)
        out.push_back(f.absoluteFilePath());

    return out;
}

void MainWindow::openFile(const QString& path)
{
    const QString abs = QFileInfo(path).absoluteFilePath();
    m_files = buildImageList(abs);

    m_index = m_files.indexOf(abs);
    if (m_index < 0)
        m_index = 0;

    loadAtIndex(m_index);
}

void MainWindow::loadAtIndex(int i)
{
    if (m_files.isEmpty())
        return;

    if (i < 0) i = m_files.size() - 1;
    if (i >= m_files.size()) i = 0;
    m_index = i;

    QImageReader reader(m_files[m_index]);
    reader.setAutoTransform(true); // good start; later you can swap to Exiv2 if you want

    const QImage img = reader.read();
    if (img.isNull()) {
        statusBar()->showMessage(QStringLiteral("Failed to load image."));
        return;
    }

    m_imgSize = img.size();
    m_view->setImage(QPixmap::fromImage(img));

    setWindowTitle(QStringLiteral("Vistara - %1")
        .arg(QFileInfo(m_files[m_index]).fileName()));

    updateStatus();
}

void MainWindow::nextImage()
{
    loadAtIndex(m_index + 1);
}

void MainWindow::prevImage()
{
    loadAtIndex(m_index - 1);
}

void MainWindow::toggleFullscreen()
{
    const bool goingFull = !isFullScreen();

    if (goingFull) {
        showFullScreen();
        if (m_toolbar)   m_toolbar->setVisible(false);
        if (statusBar()) statusBar()->setVisible(false);
    } else {
        showNormal();
        if (m_toolbar)   m_toolbar->setVisible(true);
        if (statusBar()) statusBar()->setVisible(true);
    }

    m_view->setFocus();
}

void MainWindow::updateStatus()
{
    const QString name = (m_index >= 0 && m_index < m_files.size())
        ? QFileInfo(m_files[m_index]).fileName()
        : QString();

    const QString dims = (m_imgSize.isValid())
        ? QStringLiteral("%1x%2").arg(m_imgSize.width()).arg(m_imgSize.height())
        : QString();

    statusBar()->showMessage(QStringLiteral("%1  |  %2  |  %3%")
        .arg(name, dims)
        .arg(m_zoomPct));
}
