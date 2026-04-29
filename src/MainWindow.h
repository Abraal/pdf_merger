#pragma once

#include <QMainWindow>
#include <memory>

class QListWidget;
class QPushButton;
class PdfMergeWorker;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();
private slots:
    void onAddFiles();
    void onRemoveSelected();
    void onMerge();
    void onMergeStarted();
    void onMergeFinished(bool success, const QString& message);
private:
    QListWidget* m_list;
    QPushButton* m_addBtn;
    QPushButton* m_removeBtn;
    QPushButton* m_mergeBtn;
    std::unique_ptr<PdfMergeWorker> m_worker;
};
