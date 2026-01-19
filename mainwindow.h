#pragma once

#include <QMainWindow>
#include <QStringList>
#include <QSize>

class ImageView;
class QToolBar;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

    void openFile(const QString &path);

private slots:
    void openDialog();
    void nextImage();
    void prevImage();
    void toggleFullscreen();

private:
    QStringList buildImageList(const QString &currentFilePath) const;
    void loadAtIndex(int index);
    void updateStatus();

    ImageView *m_view = nullptr;
    QToolBar  *m_toolbar = nullptr;

    QStringList m_files;
    int   m_index   = -1;
    int   m_zoomPct = 100;
    QSize m_imgSize;
};
