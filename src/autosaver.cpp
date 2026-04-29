#include "autosaver.h"

AutoSaver::AutoSaver(int intervalMs, QObject *parent)
    : QObject(parent)
{
    m_timer.setSingleShot(true);
    m_timer.setInterval(intervalMs);

    connect(&m_timer, &QTimer::timeout, this, [this]() {
        if (m_dirty) {
            emit saveRequested();
            m_dirty = false;
        }
    });
}

void AutoSaver::textChanged()
{
    m_dirty = true;
    m_timer.start();
}

void AutoSaver::reset()
{
    m_dirty = false;
    m_timer.stop();
}

bool AutoSaver::isDirty() const
{
    return m_dirty;
}
