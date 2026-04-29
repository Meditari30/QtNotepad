#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLabel>
#include <QSplitter>
#include <QShortcut>

#include "calendarwidget.h"
#include "noteeditor.h"
#include "notemanager.h"
#include "autosaver.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onDateSelected(const QDate &date);
    void onNoteListItemClicked(QListWidgetItem *item);
    void onNewNote();
    void onSaveNote();
    void onDeleteNote();
    void onAutoSaveRequested();
    void onContentChanged();

private:
    CalendarWidget *m_calendar;
    NoteEditor *m_editor;
    NoteManager *m_noteManager;
    AutoSaver *m_autoSaver;
    QListWidget *m_noteList;
    QLabel *m_statusLabel;

    QDate m_currentDate;
    QString m_currentNoteId;
    bool m_isLoading = false;

    void setupUi();
    void setupToolbar();
    void setupStatusBar();
    void setupConnections();
    void loadNotesForDate(const QDate &date);
    void loadNoteIntoEditor(const QString &id);
    void refreshCalendarHighlights();
    void updateSaveStatus(bool saved);
};

#endif // MAINWINDOW_H
