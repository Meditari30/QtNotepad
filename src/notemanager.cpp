#include "notemanager.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QUuid>
#include <QSaveFile>

QJsonObject Note::toJson() const
{
    QJsonObject obj;
    obj["id"] = id;
    obj["date"] = date.toString(Qt::ISODate);
    obj["title"] = title;
    obj["content"] = content;
    obj["created_at"] = createdAt.toString(Qt::ISODateWithMs);
    obj["modified_at"] = modifiedAt.toString(Qt::ISODateWithMs);
    return obj;
}

Note Note::fromJson(const QJsonObject &obj)
{
    Note note;
    note.id = obj["id"].toString();
    note.date = QDate::fromString(obj["date"].toString(), Qt::ISODate);
    note.title = obj["title"].toString();
    note.content = obj["content"].toString();
    note.createdAt = QDateTime::fromString(obj["created_at"].toString(), Qt::ISODateWithMs);
    note.modifiedAt = QDateTime::fromString(obj["modified_at"].toString(), Qt::ISODateWithMs);
    return note;
}

NoteManager::NoteManager(QObject *parent)
    : QObject(parent)
{
    QString docsPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    m_storageDir = docsPath + "/QtNotepad/notes";
    ensureStorageDir();
}

QString NoteManager::storageDir() const
{
    return m_storageDir;
}

void NoteManager::ensureStorageDir()
{
    QDir dir(m_storageDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
}

QString NoteManager::noteFilePath(const QString &id) const
{
    return m_storageDir + "/" + id + ".json";
}

QString NoteManager::generateId() const
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

bool NoteManager::saveNote(const Note &note)
{
    ensureStorageDir();

    QJsonDocument doc(note.toJson());
    QByteArray data = doc.toJson(QJsonDocument::Indented);

    QSaveFile file(noteFilePath(note.id));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit errorOccurred(tr("无法打开文件: %1").arg(file.errorString()));
        return false;
    }

    file.write(data);

    if (!file.commit()) {
        emit errorOccurred(tr("保存失败: %1").arg(file.errorString()));
        return false;
    }

    emit noteSaved(note.id);
    return true;
}

bool NoteManager::deleteNote(const QString &id)
{
    QString path = noteFilePath(id);
    QFile file(path);

    if (!file.exists()) {
        return true;
    }

    if (!file.remove()) {
        emit errorOccurred(tr("删除失败: %1").arg(file.errorString()));
        return false;
    }

    emit noteDeleted(id);
    return true;
}

QList<Note> NoteManager::loadNotesByDate(const QDate &date) const
{
    QList<Note> notes;
    QDir dir(m_storageDir);
    QStringList files = dir.entryList({"*.json"}, QDir::Files);

    for (const QString &fileName : files) {
        QFile file(m_storageDir + "/" + fileName);
        if (!file.open(QIODevice::ReadOnly))
            continue;

        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        if (doc.isNull())
            continue;

        Note note = Note::fromJson(doc.object());
        if (note.date == date) {
            notes.append(note);
        }
    }

    std::sort(notes.begin(), notes.end(), [](const Note &a, const Note &b) {
        return a.modifiedAt > b.modifiedAt;
    });

    return notes;
}

Note NoteManager::loadNoteById(const QString &id) const
{
    QFile file(noteFilePath(id));
    if (!file.open(QIODevice::ReadOnly))
        return Note();

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isNull())
        return Note();

    return Note::fromJson(doc.object());
}

QSet<QDate> NoteManager::getDatesWithNotes() const
{
    QSet<QDate> dates;
    QDir dir(m_storageDir);
    QStringList files = dir.entryList({"*.json"}, QDir::Files);

    for (const QString &fileName : files) {
        QFile file(m_storageDir + "/" + fileName);
        if (!file.open(QIODevice::ReadOnly))
            continue;

        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        if (doc.isNull())
            continue;

        QJsonObject obj = doc.object();
        QDate date = QDate::fromString(obj["date"].toString(), Qt::ISODate);
        if (date.isValid()) {
            dates.insert(date);
        }
    }

    return dates;
}
