#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPlainTextEdit>
#include <QSyntaxHighlighter>
#include <QFile>
#include <QTextStream>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QCloseEvent>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QTabWidget>
#include <QFontDatabase>

class JsonHighlighter;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void newFile();
    void openFile();
    bool saveFile();          // Исправлено на bool
    bool saveFileAs();        // Исправлено на bool
    void searchForward();
    void searchBackward();
    void currentTextChanged();
    void tabChanged(int index);

private:
    bool maybeSave();
    void setCurrentFile(const QString &fileName);
    QString strippedName(const QString &fullFileName);
    void createActions();
    void createMenuBar();
    void createToolBar();
    void createStatusBar();
    void setupEditor(QPlainTextEdit *editor);

    QTabWidget *tabWidget;
    QLineEdit *searchEdit;
    QAction *newAct;
    QAction *openAct;
    QAction *saveAct;
    QAction *saveAsAct;
    QAction *exitAct;
    QAction *findAct;
    QAction *findNextAct;
    QAction *findPrevAct;
    QAction *aboutAct;

    QString curFile;
    bool fileWasModified;
};

#endif // MAINWINDOW_H
