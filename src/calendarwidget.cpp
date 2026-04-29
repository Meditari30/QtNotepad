#include "calendarwidget.h"
#include <QPainter>

CalendarWidget::CalendarWidget(QWidget *parent)
    : QCalendarWidget(parent)
{
    setGridVisible(true);
    setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    setMinimumSize(300, 250);
}

void CalendarWidget::setDatesWithNotes(const QSet<QDate> &dates)
{
    m_datesWithNotes = dates;
    updateCells();
}

void CalendarWidget::addDateWithNote(const QDate &date)
{
    m_datesWithNotes.insert(date);
    updateCells();
}

void CalendarWidget::removeDateWithNote(const QDate &date)
{
    m_datesWithNotes.remove(date);
    updateCells();
}

void CalendarWidget::paintCell(QPainter *painter, const QRect &rect, QDate date) const
{
    QCalendarWidget::paintCell(painter, rect, date);

    if (m_datesWithNotes.contains(date)) {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        painter->setBrush(QColor(66, 133, 244));
        painter->setPen(Qt::NoPen);

        int dotSize = 6;
        int x = rect.center().x() - dotSize / 2;
        int y = rect.bottom() - dotSize - 2;
        painter->drawEllipse(x, y, dotSize, dotSize);

        painter->restore();
    }
}
