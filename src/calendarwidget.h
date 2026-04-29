#ifndef CALENDARWIDGET_H
#define CALENDARWIDGET_H

#include <QCalendarWidget>
#include <QSet>
#include <QDate>

class CalendarWidget : public QCalendarWidget
{
    Q_OBJECT

public:
    explicit CalendarWidget(QWidget *parent = nullptr);

    void setDatesWithNotes(const QSet<QDate> &dates);
    void addDateWithNote(const QDate &date);
    void removeDateWithNote(const QDate &date);

protected:
    void paintCell(QPainter *painter, const QRect &rect, QDate date) const override;

private:
    QSet<QDate> m_datesWithNotes;
};

#endif // CALENDARWIDGET_H
