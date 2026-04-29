#include "mainwindow.h"
#include <QToolBar>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QAction>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    m_noteManager = new NoteManager(this);
    m_autoSaver = new AutoSaver(3000, this);
    m_currentDate = QDate::currentDate();

    setupUi();
    setupToolbar();
    setupStatusBar();
    setupConnections();

    refreshCalendarHighlights();
    m_calendar->setSelectedDate(m_currentDate);
    loadNotesForDate(m_currentDate);

    setWindowTitle(tr("QtNotepad"));
    resize(900, 600);
}

void MainWindow::setupUi()
{
    auto *centralWidget = new QWidget(this);
    auto *mainLayout = new QHBoxLayout(centralWidget);

    auto *leftPanel = new QWidget(this);
    auto *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(0, 0, 0, 0);

    m_calendar = new CalendarWidget(this);
    m_noteList = new QListWidget(this);
    m_noteList->setMaximumHeight(200);

    leftLayout->addWidget(m_calendar);
    leftLayout->addWidget(m_noteList, 1);

    m_editor = new NoteEditor(this);

    auto *splitter = new QSplitter(Qt::Horizontal, this);
    splitter->addWidget(leftPanel);
    splitter->addWidget(m_editor);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 2);

    mainLayout->addWidget(splitter);
    setCentralWidget(centralWidget);
}

void MainWindow::setupToolbar()
{
    auto *toolbar = addToolBar(tr("工具栏"));
    toolbar->setMovable(false);

    auto *newAction = toolbar->addAction(tr("新建"));
    newAction->setShortcut(QKeySequence::New);
    connect(newAction, &QAction::triggered, this, &MainWindow::onNewNote);

    auto *saveAction = toolbar->addAction(tr("保存"));
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveNote);

    auto *deleteAction = toolbar->addAction(tr("删除"));
    deleteAction->setShortcut(QKeySequence::Delete);
    connect(deleteAction, &QAction::triggered, this, &MainWindow::onDeleteNote);
}

void MainWindow::setupStatusBar()
{
    m_statusLabel = new QLabel(tr("就绪"), this);
    statusBar()->addPermanentWidget(m_statusLabel);
}

void MainWindow::setupConnections()
{
    connect(m_calendar, &QCalendarWidget::clicked, this, &MainWindow::onDateSelected);
    connect(m_noteList, &QListWidget::itemClicked, this, &MainWindow::onNoteListItemClicked);
    connect(m_editor, &NoteEditor::contentChanged, this, &MainWindow::onContentChanged);
    connect(m_autoSaver, &AutoSaver::saveRequested, this, &MainWindow::onAutoSaveRequested);
    connect(m_noteManager, &NoteManager::errorOccurred, this, [this](const QString &msg) {
        statusBar()->showMessage(msg, 5000);
    });
}

void MainWindow::onDateSelected(const QDate &date)
{
    if (m_autoSaver->isDirty()) {
        onAutoSaveRequested();
    }
    m_currentDate = date;
    loadNotesForDate(date);
}

void MainWindow::onNoteListItemClicked(QListWidgetItem *item)
{
    if (m_autoSaver->isDirty()) {
        onAutoSaveRequested();
    }
    QString id = item->data(Qt::UserRole).toString();
    loadNoteIntoEditor(id);
}

void MainWindow::onNewNote()
{
    if (m_autoSaver->isDirty()) {
        onAutoSaveRequested();
    }

    m_currentNoteId.clear();
    m_editor->clear();
    m_autoSaver->reset();
    updateSaveStatus(true);
}

void MainWindow::onSaveNote()
{
    Note note;
    note.date = m_currentDate;
    note.title = m_editor->title();
    note.content = m_editor->content();
    note.modifiedAt = QDateTime::currentDateTime();

    if (m_currentNoteId.isEmpty()) {
        note.id = m_noteManager->generateId();
        note.createdAt = QDateTime::currentDateTime();
    } else {
        Note existing = m_noteManager->loadNoteById(m_currentNoteId);
        note.id = m_currentNoteId;
        note.createdAt = existing.createdAt.isValid() ? existing.createdAt : QDateTime::currentDateTime();
    }

    if (note.title.isEmpty() && note.content.isEmpty()) {
        statusBar()->showMessage(tr("笔记为空，未保存"), 3000);
        return;
    }

    if (m_noteManager->saveNote(note)) {
        m_currentNoteId = note.id;
        m_autoSaver->reset();
        updateSaveStatus(true);
        refreshCalendarHighlights();
        loadNotesForDate(m_currentDate);
    }
}

void MainWindow::onDeleteNote()
{
    if (m_currentNoteId.isEmpty()) {
        return;
    }

    auto reply = QMessageBox::question(this, tr("确认删除"),
        tr("确定要删除这条笔记吗？"),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        m_noteManager->deleteNote(m_currentNoteId);
        m_currentNoteId.clear();
        m_editor->clear();
        m_autoSaver->reset();
        refreshCalendarHighlights();
        loadNotesForDate(m_currentDate);
        updateSaveStatus(true);
    }
}

void MainWindow::onAutoSaveRequested()
{
    if (m_editor->title().isEmpty() && m_editor->content().isEmpty()) {
        return;
    }
    onSaveNote();
}

void MainWindow::onContentChanged()
{
    if (m_isLoading) return;
    m_autoSaver->textChanged();
    updateSaveStatus(false);
}

void MainWindow::loadNotesForDate(const QDate &date)
{
    m_noteList->clear();
    QList<Note> notes = m_noteManager->loadNotesByDate(date);

    for (const Note &note : notes) {
        QString display = note.title.isEmpty() ? tr("无标题") : note.title;
        auto *item = new QListWidgetItem(display);
        item->setData(Qt::UserRole, note.id);
        m_noteList->addItem(item);
    }

    if (!notes.isEmpty()) {
        m_noteList->setCurrentRow(0);
        loadNoteIntoEditor(notes.first().id);
    } else {
        m_currentNoteId.clear();
        m_editor->clear();
        m_autoSaver->reset();
        updateSaveStatus(true);
    }
}

void MainWindow::loadNoteIntoEditor(const QString &id)
{
    m_isLoading = true;
    Note note = m_noteManager->loadNoteById(id);
    m_currentNoteId = note.id;
    m_editor->setTitle(note.title);
    m_editor->setContent(note.content);
    m_autoSaver->reset();
    updateSaveStatus(true);
    m_isLoading = false;
}

void MainWindow::refreshCalendarHighlights()
{
    QSet<QDate> dates = m_noteManager->getDatesWithNotes();
    m_calendar->setDatesWithNotes(dates);
}

void MainWindow::updateSaveStatus(bool saved)
{
    if (saved) {
        m_statusLabel->setText(tr("已保存"));
        m_statusLabel->setStyleSheet("QLabel { color: green; }");
    } else {
        m_statusLabel->setText(tr("未保存"));
        m_statusLabel->setStyleSheet("QLabel { color: orange; }");
    }
}
