#include "MainWindow.h"
#include <QListWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QThread>
#include "backend/QpdfCliMerger.h"
#include "backend/PdfMergeWorker.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    QWidget* central = new QWidget(this);
    setCentralWidget(central);
    m_list = new QListWidget(this);
    m_list->setDragDropMode(QAbstractItemView::InternalMove);
    m_addBtn = new QPushButton("Add", this);
    m_removeBtn = new QPushButton("Remove", this);
    m_mergeBtn = new QPushButton("Merge", this);
    m_mergeBtn->setEnabled(false);

    QHBoxLayout* hl = new QHBoxLayout();
    hl->addWidget(m_addBtn);
    hl->addWidget(m_removeBtn);
    hl->addWidget(m_mergeBtn);

    QVBoxLayout* vl = new QVBoxLayout(central);
    vl->addWidget(m_list);
    vl->addLayout(hl);

    connect(m_addBtn, &QPushButton::clicked, this, &MainWindow::onAddFiles);
    connect(m_removeBtn, &QPushButton::clicked, this, &MainWindow::onRemoveSelected);
    connect(m_mergeBtn, &QPushButton::clicked, this, &MainWindow::onMerge);
    connect(m_list, &QListWidget::itemChanged, this, [this]{ m_mergeBtn->setEnabled(m_list->count()>=2); });

    auto merger = std::make_unique<QpdfCliMerger>(QStringLiteral("qpdf.exe"));
    m_worker = std::make_unique<PdfMergeWorker>(std::move(merger));
    QThread* thread = new QThread(this);
    m_worker->moveToThread(thread);
    connect(thread, &QThread::finished, m_worker.get(), &QObject::deleteLater);
    thread->start();

    connect(this, &MainWindow::destroyed, thread, &QThread::quit);
    connect(this, &MainWindow::destroyed, thread, &QThread::wait);

    connect(m_worker.get(), &PdfMergeWorker::started, this, &MainWindow::onMergeStarted);
    connect(m_worker.get(), &PdfMergeWorker::finished, this, &MainWindow::onMergeFinished);
}

MainWindow::~MainWindow() {}

void MainWindow::onAddFiles() {
    QStringList files = QFileDialog::getOpenFileNames(this, "Select PDFs", QString(), "PDF Files (*.pdf)");
    for (const QString& f : files) m_list->addItem(f);
    m_mergeBtn->setEnabled(m_list->count()>=2);
}

void MainWindow::onRemoveSelected() {
    qDeleteAll(m_list->selectedItems());
    m_mergeBtn->setEnabled(m_list->count()>=2);
}

void MainWindow::onMerge() {
    QString out = QFileDialog::getSaveFileName(this, "Save merged PDF", QString(), "PDF Files (*.pdf)");
    if (out.isEmpty()) return;
    QStringList inputs;
    for (int i=0;i<m_list->count();++i) inputs << m_list->item(i)->text();
    QMetaObject::invokeMethod(m_worker.get(), "doMerge", Qt::QueuedConnection,
        Q_ARG(QStringList, inputs), Q_ARG(QString, out));
    m_mergeBtn->setEnabled(false);
    m_addBtn->setEnabled(false);
    m_removeBtn->setEnabled(false);
}

void MainWindow::onMergeStarted() { statusBar()->showMessage("Merging..."); }

void MainWindow::onMergeFinished(bool success, const QString& message) {
    statusBar()->clearMessage();
    m_mergeBtn->setEnabled(m_list->count()>=2);
    m_addBtn->setEnabled(true);
    m_removeBtn->setEnabled(true);
    if (success) QMessageBox::information(this, "Success", message);
    else QMessageBox::critical(this, "Error", message);
}
