#ifndef NOTEMANAGER_H
#define NOTEMANAGER_H

#include <QObject>
#include <QDate>
#include <QString>
#include <QList>
#include <QSet>
#include <QJsonObject>

struct Note {
    QString id;
    QDate date;
    QString title;
    QString content;
    QDateTime createdAt;
    QDateTime modifiedAt;

    QJsonObject toJson() const;
    static Note fromJson(const QJsonObject &obj);
};

class NoteManager : public QObject
{
    Q_OBJECT

public:
    explicit NoteManager(QObject *parent = nullptr);

    QString storageDir() const;

    bool saveNote(const Note &note);
    bool deleteNote(const QString &id);

    QList<Note> loadNotesByDate(const QDate &date) const;
    Note loadNoteById(const QString &id) const;
    QSet<QDate> getDatesWithNotes() const;

    QString generateId() const;

signals:
    void noteSaved(const QString &id);
    void noteDeleted(const QString &id);
    void errorOccurred(const QString &message);

private:
    QString m_storageDir;
    QString noteFilePath(const QString &id) const;
    void ensureStorageDir();
};

#endif // NOTEMANAGER_H
