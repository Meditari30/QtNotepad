#ifndef AUTOSAVER_H
#define AUTOSAVER_H

#include <QObject>
#include <QTimer>

class AutoSaver : public QObject
{
    Q_OBJECT

public:
    explicit AutoSaver(int intervalMs = 3000, QObject *parent = nullptr);

    void textChanged();
    void reset();
    bool isDirty() const;

signals:
    void saveRequested();

private:
    QTimer m_timer;
    bool m_dirty = false;
};

#endif // AUTOSAVER_H
