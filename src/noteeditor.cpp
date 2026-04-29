#include "noteeditor.h"

NoteEditor::NoteEditor(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_titleEdit = new QLineEdit(this);
    m_titleEdit->setPlaceholderText(tr("笔记标题..."));
    m_titleEdit->setStyleSheet("QLineEdit { font-size: 16px; font-weight: bold; padding: 8px; }");

    m_contentEdit = new QTextEdit(this);
    m_contentEdit->setPlaceholderText(tr("开始输入笔记内容..."));
    m_contentEdit->setStyleSheet("QTextEdit { font-size: 14px; padding: 8px; }");
    m_contentEdit->setAcceptRichText(false);

    m_charCount = new QLabel("0 字", this);
    m_charCount->setAlignment(Qt::AlignRight);
    m_charCount->setStyleSheet("QLabel { color: gray; padding: 4px; }");

    layout->addWidget(m_titleEdit);
    layout->addWidget(m_contentEdit, 1);
    layout->addWidget(m_charCount);

    connect(m_titleEdit, &QLineEdit::textChanged, this, &NoteEditor::contentChanged);
    connect(m_contentEdit, &QTextEdit::textChanged, this, [this]() {
        updateCharCount();
        emit contentChanged();
    });
}

QString NoteEditor::title() const
{
    return m_titleEdit->text();
}

QString NoteEditor::content() const
{
    return m_contentEdit->toPlainText();
}

void NoteEditor::setTitle(const QString &title)
{
    m_titleEdit->blockSignals(true);
    m_titleEdit->setText(title);
    m_titleEdit->blockSignals(false);
}

void NoteEditor::setContent(const QString &content)
{
    m_contentEdit->blockSignals(true);
    m_contentEdit->setPlainText(content);
    m_contentEdit->blockSignals(false);
    updateCharCount();
}

void NoteEditor::clear()
{
    m_titleEdit->blockSignals(true);
    m_contentEdit->blockSignals(true);
    m_titleEdit->clear();
    m_contentEdit->clear();
    m_titleEdit->blockSignals(false);
    m_contentEdit->blockSignals(false);
    updateCharCount();
}

void NoteEditor::setReadOnly(bool readOnly)
{
    m_titleEdit->setReadOnly(readOnly);
    m_contentEdit->setReadOnly(readOnly);
}

void NoteEditor::updateCharCount()
{
    int count = m_contentEdit->toPlainText().length();
    m_charCount->setText(QString("%1 字").arg(count));
}
