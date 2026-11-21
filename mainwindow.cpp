#include "mainwindow.h"

#include <QAction>
#include <QCloseEvent>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QInputDialog>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QRegularExpression>
#include <QStatusBar>
#include <QTextCursor>
#include <QTextDocument>
#include <QToolBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setMinimumSize(700, 450);
    resize(1100, 720);

    createEditor();
    createMenus();
    createToolbar();
    createStatusBar();
    applyTheme();

    connect(editor, &QPlainTextEdit::textChanged,
            this, [this]() {
                updateStatus();
                updateWindowTitle();
            });

    connect(editor, &QPlainTextEdit::cursorPositionChanged,
            this, &MainWindow::updateStatus);

    updateStatus();
    updateWindowTitle();
}

void MainWindow::createEditor()
{
    editor = new QPlainTextEdit(this);
    editor->setObjectName("editor");
    editor->setPlaceholderText("Start writing your thoughts...");
    editor->setLineWrapMode(QPlainTextEdit::WidgetWidth);

    QFont font("Consolas", 12);
    editor->setFont(font);

    setCentralWidget(editor);
}

void MainWindow::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu("&File");

    QAction *newAction = fileMenu->addAction("&New");
    newAction->setShortcut(QKeySequence::New);

    QAction *openAction = fileMenu->addAction("&Open...");
    openAction->setShortcut(QKeySequence::Open);

    QAction *saveAction = fileMenu->addAction("&Save");
    saveAction->setShortcut(QKeySequence::Save);

    QAction *saveAsAction = fileMenu->addAction("Save &As...");
    saveAsAction->setShortcut(QKeySequence::SaveAs);

    fileMenu->addSeparator();

    QAction *exitAction = fileMenu->addAction("E&xit");
    exitAction->setShortcut(QKeySequence::Quit);

    QMenu *editMenu = menuBar()->addMenu("&Edit");

    QAction *undoAction = editMenu->addAction("&Undo");
    undoAction->setShortcut(QKeySequence::Undo);

    QAction *redoAction = editMenu->addAction("&Redo");
    redoAction->setShortcut(QKeySequence::Redo);

    editMenu->addSeparator();

    QAction *cutAction = editMenu->addAction("Cu&t");
    cutAction->setShortcut(QKeySequence::Cut);

    QAction *copyAction = editMenu->addAction("&Copy");
    copyAction->setShortcut(QKeySequence::Copy);

    QAction *pasteAction = editMenu->addAction("&Paste");
    pasteAction->setShortcut(QKeySequence::Paste);

    QAction *selectAllAction = editMenu->addAction("Select &All");
    selectAllAction->setShortcut(QKeySequence::SelectAll);

    editMenu->addSeparator();

    QAction *findAction = editMenu->addAction("&Find...");
    findAction->setShortcut(QKeySequence::Find);

    QAction *replaceAction = editMenu->addAction("&Replace All...");

    QMenu *formatMenu = menuBar()->addMenu("F&ormat");
    QAction *fontSizeAction = formatMenu->addAction("Change &Font Size...");

    QMenu *viewMenu = menuBar()->addMenu("&View");
    QAction *themeAction = viewMenu->addAction("Toggle &Dark/Light Theme");

    QMenu *helpMenu = menuBar()->addMenu("&Help");
    QAction *aboutAction = helpMenu->addAction("&About NoteX");

    connect(newAction, &QAction::triggered, this, &MainWindow::newFile);
    connect(openAction, &QAction::triggered, this, [this]() { openFile(); });
    connect(saveAction, &QAction::triggered, this, [this]() { saveFile(); });
    connect(saveAsAction, &QAction::triggered, this, [this]() { saveFileAs(); });
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    connect(undoAction, &QAction::triggered, editor, &QPlainTextEdit::undo);
    connect(redoAction, &QAction::triggered, editor, &QPlainTextEdit::redo);
    connect(cutAction, &QAction::triggered, editor, &QPlainTextEdit::cut);
    connect(copyAction, &QAction::triggered, editor, &QPlainTextEdit::copy);
    connect(pasteAction, &QAction::triggered, editor, &QPlainTextEdit::paste);
    connect(selectAllAction, &QAction::triggered, editor, &QPlainTextEdit::selectAll);

    connect(findAction, &QAction::triggered, this, &MainWindow::findText);
    connect(replaceAction, &QAction::triggered, this, &MainWindow::replaceText);
    connect(fontSizeAction, &QAction::triggered, this, &MainWindow::changeFontSize);
    connect(themeAction, &QAction::triggered, this, &MainWindow::toggleTheme);

    connect(aboutAction, &QAction::triggered, this, [this]() {
        QMessageBox::about(
            this,
            "About NoteX",
            "NoteX 1.0\n\nA simple desktop text editor built with C++ and Qt."
        );
    });
}

void MainWindow::createToolbar()
{
    QToolBar *toolbar = addToolBar("Main Toolbar");
    toolbar->setMovable(false);
    toolbar->setFloatable(false);

    QAction *newAction = toolbar->addAction("New");
    QAction *openAction = toolbar->addAction("Open");
    QAction *saveAction = toolbar->addAction("Save");

    toolbar->addSeparator();

    QAction *findAction = toolbar->addAction("Find");
    QAction *themeAction = toolbar->addAction("Theme");

    connect(newAction, &QAction::triggered, this, &MainWindow::newFile);
    connect(openAction, &QAction::triggered, this, [this]() { openFile(); });
    connect(saveAction, &QAction::triggered, this, [this]() { saveFile(); });
    connect(findAction, &QAction::triggered, this, &MainWindow::findText);
    connect(themeAction, &QAction::triggered, this, &MainWindow::toggleTheme);
}

void MainWindow::createStatusBar()
{
    statusLabel = new QLabel(this);
    statusBar()->addPermanentWidget(statusLabel);
}

void MainWindow::updateStatus()
{
    const QString text = editor->toPlainText();
    const int characters = text.length();

    const int words = text.split(
        QRegularExpression("\\s+"),
        Qt::SkipEmptyParts
    ).size();

    const QTextCursor cursor = editor->textCursor();
    const int line = cursor.blockNumber() + 1;
    const int column = cursor.positionInBlock() + 1;

    statusLabel->setText(
        QString("Words: %1   Characters: %2   Line: %3   Column: %4")
            .arg(words)
            .arg(characters)
            .arg(line)
            .arg(column)
    );
}

void MainWindow::updateWindowTitle()
{
    const QString name = currentFile.isEmpty()
        ? "Untitled"
        : QFileInfo(currentFile).fileName();

    const QString modified = editor->document()->isModified() ? "*" : "";

    setWindowTitle(modified + name + " - NoteX");
}

bool MainWindow::maybeSave()
{
    if (!editor->document()->isModified())
        return true;

    const QMessageBox::StandardButton answer = QMessageBox::warning(
        this,
        "Unsaved Changes",
        "You have unsaved changes. Do you want to save them?",
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel,
        QMessageBox::Save
    );

    if (answer == QMessageBox::Save)
        return saveFile();

    if (answer == QMessageBox::Discard)
        return true;

    return false;
}

void MainWindow::newFile()
{
    if (!maybeSave())
        return;

    editor->clear();
    currentFile.clear();
    editor->document()->setModified(false);

    updateWindowTitle();
    updateStatus();
}

bool MainWindow::openFile()
{
    if (!maybeSave())
        return false;

    const QString path = QFileDialog::getOpenFileName(
        this,
        "Open File",
        QString(),
        "Text Files (*.txt);;All Files (*)"
    );

    if (path.isEmpty())
        return false;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(
            this,
            "Open Failed",
            "Could not open the selected file:\n" + file.errorString()
        );
        return false;
    }

    const QByteArray contents = file.readAll();
    if (file.error() != QFileDevice::NoError) {
        QMessageBox::critical(
            this,
            "Read Failed",
            "Could not read the selected file:\n" + file.errorString()
        );
        return false;
    }

    editor->setPlainText(QString::fromUtf8(contents));
    currentFile = path;
    editor->document()->setModified(false);

    updateWindowTitle();
    updateStatus();
    return true;
}

bool MainWindow::saveFile()
{
    if (currentFile.isEmpty())
        return saveFileAs();

    QFile file(currentFile);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(
            this,
            "Save Failed",
            "Could not save the file:\n" + file.errorString()
        );
        return false;
    }

    const QByteArray contents = editor->toPlainText().toUtf8();
    const qint64 written = file.write(contents);

    if (written != contents.size()) {
        QMessageBox::critical(
            this,
            "Save Failed",
            "The file could not be written completely:\n" + file.errorString()
        );
        return false;
    }

    file.close();
    editor->document()->setModified(false);
    updateWindowTitle();
    return true;
}

bool MainWindow::saveFileAs()
{
    QString path = QFileDialog::getSaveFileName(
        this,
        "Save File",
        currentFile,
        "Text Files (*.txt);;All Files (*)"
    );

    if (path.isEmpty())
        return false;

    if (QFileInfo(path).suffix().isEmpty())
        path += ".txt";

    const QString previousFile = currentFile;
    currentFile = path;

    if (!saveFile()) {
        currentFile = previousFile;
        updateWindowTitle();
        return false;
    }

    return true;
}

void MainWindow::findText()
{
    bool ok = false;

    const QString search = QInputDialog::getText(
        this,
        "Find",
        "Find text:",
        QLineEdit::Normal,
        QString(),
        &ok
    );

    if (!ok || search.isEmpty())
        return;

    if (!editor->find(search)) {
        QTextCursor cursor(editor->document());
        cursor.movePosition(QTextCursor::Start);
        editor->setTextCursor(cursor);

        if (!editor->find(search)) {
            QMessageBox::information(this, "Find", "Text not found.");
        }
    }
}

void MainWindow::replaceText()
{
    bool ok = false;

    const QString search = QInputDialog::getText(
        this, "Replace All", "Find:", QLineEdit::Normal, QString(), &ok
    );

    if (!ok || search.isEmpty())
        return;

    const QString replacement = QInputDialog::getText(
        this, "Replace All", "Replace with:",
        QLineEdit::Normal, QString(), &ok
    );

    if (!ok)
        return;

    QTextDocument *document = editor->document();
    QTextCursor cursor(document);
    cursor.beginEditBlock();

    int count = 0;
    cursor.movePosition(QTextCursor::Start);

    while (true) {
        cursor = document->find(search, cursor);
        if (cursor.isNull())
            break;

        cursor.insertText(replacement);
        ++count;
    }

    cursor.endEditBlock();

    QMessageBox::information(
        this,
        "Replace All",
        QString("Replaced %1 occurrence(s).").arg(count)
    );
}

void MainWindow::changeFontSize()
{
    bool ok = false;

    const int currentSize = editor->font().pointSize() > 0
        ? editor->font().pointSize()
        : 12;

    const int size = QInputDialog::getInt(
        this,
        "Font Size",
        "Font size:",
        currentSize,
        8,
        48,
        1,
        &ok
    );

    if (!ok)
        return;

    QFont font = editor->font();
    font.setPointSize(size);
    editor->setFont(font);
}

void MainWindow::toggleTheme()
{
    darkMode = !darkMode;
    applyTheme();
}

void MainWindow::applyTheme()
{
    if (darkMode) {
        setStyleSheet(R"(
            QMainWindow { background: #17191f; }
            QMenuBar { background: #17191f; color: #eeeeee; padding: 5px; }
            QMenuBar::item:selected { background: #343b4b; }
            QMenu { background: #242833; color: white; border: 1px solid #3a4050; }
            QMenu::item:selected { background: #4263eb; }
            QToolBar { background: #17191f; border: none; spacing: 8px; padding: 9px; }
            QToolBar QToolButton {
                background: #292d38; color: white; border: none;
                border-radius: 5px; padding: 8px 16px;
            }
            QToolBar QToolButton:hover { background: #4263eb; }
            QPlainTextEdit {
                background: #20232b; color: #e8eaf0; border: none;
                padding: 20px; selection-background-color: #4263eb;
            }
            QStatusBar { background: #17191f; color: #aab1c2; }
            QStatusBar::item { border: none; }
            QInputDialog, QMessageBox { background: #242833; }
        )");
    } else {
        setStyleSheet(R"(
            QMainWindow { background: #f5f6fa; }
            QMenuBar { background: #ffffff; color: #222222; padding: 5px; }
            QMenuBar::item:selected { background: #e4e9f5; }
            QMenu { background: #ffffff; color: #222222; border: 1px solid #dddddd; }
            QMenu::item:selected { background: #dce6ff; }
            QToolBar { background: #ffffff; border: none; spacing: 8px; padding: 9px; }
            QToolBar QToolButton {
                background: #edf0f5; color: #222222; border: none;
                border-radius: 5px; padding: 8px 16px;
            }
            QToolBar QToolButton:hover { background: #cbd8fa; }
            QPlainTextEdit {
                background: #ffffff; color: #222222; border: none;
                padding: 20px; selection-background-color: #b9ccff;
            }
            QStatusBar { background: #ffffff; color: #555555; }
            QStatusBar::item { border: none; }
        )");
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave())
        event->accept();
    else
        event->ignore();
}
