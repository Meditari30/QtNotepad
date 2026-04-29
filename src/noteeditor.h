#ifndef NOTEEDITOR_H
#define NOTEEDITOR_H

#include <QWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QLabel>

class NoteEditor : public QWidget
{
    Q_OBJECT

public:
    explicit NoteEditor(QWidget *parent = nullptr);

    QString title() const;
    QString content() const;

    void setTitle(const QString &title);
    void setContent(const QString &content);
    void clear();
    void setReadOnly(bool readOnly);

signals:
    void contentChanged();

private:
    QLineEdit *m_titleEdit;
    QTextEdit *m_contentEdit;
    QLabel *m_charCount;

    void updateCharCount();
};

#endif // NOTEEDITOR_H
