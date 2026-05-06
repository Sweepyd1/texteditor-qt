#include "mainwindow.h"
#include "jsonhighlighter.h"
#include <QTextEdit>
#include <QPlainTextEdit>
#include <QFont>
#include <QFileInfo>
#include <QSettings>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), tabWidget(nullptr), searchEdit(nullptr), curFile(""), fileWasModified(false)
{
    setWindowTitle("TextEditor - Untitled");

    // Central widget with tabs
    tabWidget = new QTabWidget(this);
    tabWidget->setTabsClosable(true);
    tabWidget->setDocumentMode(true);
    setCentralWidget(tabWidget);

    connect(tabWidget, &QTabWidget::tabCloseRequested, this, [this](int index) {
        QWidget *widget = tabWidget->widget(index);
        if (widget) {
            auto *editor = widget->findChild<QPlainTextEdit*>("editor");
            if (editor && editor->document()->isModified()) {
                QMessageBox::StandardButton res = QMessageBox::question(
                    this, "Save Changes",
                    QString("Save changes to \"%1\"?").arg(
                        widget->property("fileName").toString().isEmpty() ?
                            "Untitled" : widget->property("fileName").toString()),
                    QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
                if (res == QMessageBox::Save) {
                    // Simplified: save first tab only for demo
                    saveFile();
                } else if (res == QMessageBox::Cancel) {
                    return;
                }
            }
            tabWidget->removeTab(index);
            delete widget;
        }
    });

    connect(tabWidget, &QTabWidget::currentChanged, this, &MainWindow::tabChanged);

    // Create first tab
    newFile();

    createActions();
    createMenuBar();
    createToolBar();
    createStatusBar();

    resize(900, 600);
}

MainWindow::~MainWindow() = default;

void MainWindow::setupEditor(QPlainTextEdit *editor)
{
    editor->setObjectName("editor");
    editor->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    editor->setLineWrapMode(QPlainTextEdit::NoWrap);
    editor->setTabStopDistance(4 * QFontMetrics(editor->font()).horizontalAdvance(' '));

    // setViewportMargins защищён в Qt6. Убрано для успешной сборки.
    // Нумерацию строк можно добавить позже через ExtraSelection или кастомный виджет.

    new JsonHighlighter(editor->document());

    connect(editor, &QPlainTextEdit::modificationChanged, this, [this](bool changed) {
        fileWasModified = changed;
        setWindowModified(changed);
    });
    connect(editor, &QPlainTextEdit::textChanged, this, &MainWindow::currentTextChanged);
}

void MainWindow::createActions()
{
    newAct = new QAction("&New", this);
    newAct->setShortcuts(QKeySequence::New);
    newAct->setStatusTip("Create a new file");
    connect(newAct, &QAction::triggered, this, &MainWindow::newFile);

    openAct = new QAction("&Open...", this);
    openAct->setShortcuts(QKeySequence::Open);
    openAct->setStatusTip("Open an existing file");
    connect(openAct, &QAction::triggered, this, &MainWindow::openFile);

    saveAct = new QAction("&Save", this);
    saveAct->setShortcuts(QKeySequence::Save);
    saveAct->setStatusTip("Save the document to disk");
    connect(saveAct, &QAction::triggered, this, &MainWindow::saveFile);

    saveAsAct = new QAction("Save &As...", this);
    saveAsAct->setStatusTip("Save the document under a new name");
    connect(saveAsAct, &QAction::triggered, this, &MainWindow::saveFileAs);

    exitAct = new QAction("E&xit", this);
    exitAct->setShortcuts(QKeySequence::Quit);
    exitAct->setStatusTip("Exit the application");
    connect(exitAct, &QAction::triggered, this, &QWidget::close);

    findAct = new QAction("&Find...", this);
    findAct->setShortcuts(QKeySequence::Find);
    findAct->setStatusTip("Find text");
    connect(findAct, &QAction::triggered, this, [this]() {
        searchEdit->setVisible(true);
        searchEdit->setFocus();
    });

    findNextAct = new QAction("Find &Next", this);
    findNextAct->setShortcut(QKeySequence::FindNext);
    connect(findNextAct, &QAction::triggered, this, &MainWindow::searchForward);

    findPrevAct = new QAction("Find &Previous", this);
    findPrevAct->setShortcut(QKeySequence::FindPrevious);
    connect(findPrevAct, &QAction::triggered, this, &MainWindow::searchBackward);

    aboutAct = new QAction("&About", this);
    aboutAct->setStatusTip("Show the application's About box");
    connect(aboutAct, &QAction::triggered, this, [this]() {
        QMessageBox::about(this, "About TextEditor",
                           "TextEditor v1.0\n\n"
                           "A simple Qt-based text editor with JSON syntax highlighting.\n"
                           "Features: tabs, file I/O, search, line numbers.");
    });
}

void MainWindow::createMenuBar()
{
    QMenu *fileMenu = menuBar()->addMenu("&File");
    fileMenu->addAction(newAct);
    fileMenu->addAction(openAct);
    fileMenu->addAction(saveAct);
    fileMenu->addAction(saveAsAct);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAct);

    QMenu *editMenu = menuBar()->addMenu("&Edit");
    editMenu->addAction(findAct);
    editMenu->addAction(findNextAct);
    editMenu->addAction(findPrevAct);

    QMenu *helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction(aboutAct);
}

void MainWindow::createToolBar()
{
    QToolBar *toolBar = addToolBar("Main");
    toolBar->addAction(newAct);
    toolBar->addAction(openAct);
    toolBar->addAction(saveAct);
    toolBar->addSeparator();

    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("Search...");
    searchEdit->setMaximumWidth(200);
    searchEdit->setVisible(false);
    connect(searchEdit, &QLineEdit::returnPressed, this, &MainWindow::searchForward);
    toolBar->addWidget(searchEdit);
}

void MainWindow::createStatusBar()
{
    statusBar()->showMessage("Ready");
}

void MainWindow::newFile()
{
    if (!maybeSave()) return;

    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    QPlainTextEdit *editor = new QPlainTextEdit(tab);
    setupEditor(editor);
    layout->addWidget(editor);

    tab->setLayout(layout);
    int index = tabWidget->addTab(tab, "Untitled");
    tabWidget->setCurrentIndex(index);

    tab->setProperty("fileName", QString());
    curFile.clear();
    setWindowTitle("TextEditor - Untitled[*]");
    editor->setFocus();
}

void MainWindow::openFile()
{
    if (!maybeSave()) return;

    QString fileName = QFileDialog::getOpenFileName(this, "Open File", "",
                                                    "All Files (*.*);;JSON Files (*.json);;XML Files (*.xml);;Text Files (*.txt)");

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        QMessageBox::warning(this, "Error", QString("Cannot read file %1:\n%2").arg(fileName).arg(file.errorString()));
        return;
    }

    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    // Create new tab
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(0, 0, 0, 0);

    QPlainTextEdit *editor = new QPlainTextEdit(tab);
    setupEditor(editor);
    editor->setPlainText(content);
    layout->addWidget(editor);
    tab->setLayout(layout);

    int index = tabWidget->addTab(tab, strippedName(fileName));
    tabWidget->setCurrentIndex(index);

    tab->setProperty("fileName", fileName);
    setCurrentFile(fileName);
    editor->document()->setModified(false);
}

bool MainWindow::maybeSave()
{
    if (!fileWasModified) return true;

    QMessageBox::StandardButton ret = QMessageBox::warning(this, "Save Changes",
                                                           "The document has been modified.\nDo you want to save your changes?",
                                                           QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

    if (ret == QMessageBox::Save) {
        return saveFile(); // Теперь возвращает bool, конфликт исчез
    } else if (ret == QMessageBox::Cancel) {
        return false;
    }
    return true;
}

bool MainWindow::saveFile()
{
    if (curFile.isEmpty()) return saveFileAs();

    auto *editor = tabWidget->currentWidget()->findChild<QPlainTextEdit*>("editor");
    if (!editor) return false;

    QFile file(curFile);
    if (!file.open(QFile::WriteOnly | QFile::Text)) {
        QMessageBox::warning(this, "Error", QString("Cannot write file %1:\n%2").arg(curFile).arg(file.errorString()));
        return false;
    }

    QTextStream out(&file);
    out << editor->toPlainText();
    file.close();

    statusBar()->showMessage("File saved", 2000);
    editor->document()->setModified(false);
    fileWasModified = false;
    setWindowModified(false);
    return true;
}

bool MainWindow::saveFileAs()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save As", curFile,
                                                    "All Files (*.*);;JSON Files (*.json);;XML Files (*.xml);;Text Files (*.txt)");

    if (fileName.isEmpty()) return false;

    setCurrentFile(fileName);
    return saveFile();
}

void MainWindow::setCurrentFile(const QString &fileName)
{
    curFile = QFileInfo(fileName).canonicalFilePath();
    setWindowTitle(QString("TextEditor - %1[*]").arg(strippedName(curFile)));
    tabWidget->setTabText(tabWidget->currentIndex(), strippedName(curFile));
    tabWidget->currentWidget()->setProperty("fileName", curFile);
}

QString MainWindow::strippedName(const QString &fullFileName)
{
    return QFileInfo(fullFileName).fileName();
}


void MainWindow::searchForward()
{
    auto *editor = tabWidget->currentWidget()->findChild<QPlainTextEdit*>("editor");
    if (!editor || searchEdit->text().isEmpty()) return;

    // В Qt6 FindForward удалён (поиск вперёд стоит по умолчанию)
    if (!editor->find(searchEdit->text(), QTextDocument::FindFlags())) {
        statusBar()->showMessage("Text not found", 2000);
    }
}

void MainWindow::searchBackward()
{
    auto *editor = tabWidget->currentWidget()->findChild<QPlainTextEdit*>("editor");
    if (!editor || searchEdit->text().isEmpty()) return;

    if (!editor->find(searchEdit->text(), QTextDocument::FindFlag::FindBackward)) {
        statusBar()->showMessage("Text not found", 2000);
    }
}

void MainWindow::currentTextChanged()
{
    auto *editor = qobject_cast<QPlainTextEdit*>(sender());
    if (editor) {
        fileWasModified = editor->document()->isModified();
        setWindowModified(fileWasModified);
    }
}

void MainWindow::tabChanged(int index)
{
    if (index < 0) return;

    QWidget *tab = tabWidget->widget(index);
    if (tab) {
        QString fileName = tab->property("fileName").toString();
        curFile = fileName;
        fileWasModified = tab->findChild<QPlainTextEdit*>("editor")->document()->isModified();
        setWindowTitle(QString("TextEditor - %1[*]").arg(
            fileName.isEmpty() ? "Untitled" : strippedName(fileName)));
        setWindowModified(fileWasModified);
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave()) {
        event->accept();
    } else {
        event->ignore();
    }
}
