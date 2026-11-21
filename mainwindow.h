#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

class QPlainTextEdit;
class QLabel;
class QCloseEvent;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    QPlainTextEdit *editor = nullptr;
    QLabel *statusLabel = nullptr;

    QString currentFile;
    bool darkMode = true;

    void createEditor();
    void createMenus();
    void createToolbar();
    void createStatusBar();
    void applyTheme();

    bool maybeSave();
    bool saveFile();
    bool saveFileAs();
    bool openFile();

    void newFile();
    void findText();
    void replaceText();
    void changeFontSize();
    void toggleTheme();

    void updateStatus();
    void updateWindowTitle();
};

#endif // MAINWINDOW_H
