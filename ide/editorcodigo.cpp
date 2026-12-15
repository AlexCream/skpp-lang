#include "editorcodigo.h"
#include <QPainter>
#include <QTextBlock>
#include <QScrollBar>

EditorCodigo::EditorCodigo(QWidget *parent)
    : QPlainTextEdit(parent)
{
    // Desactivar line wrap
    setLineWrapMode(QPlainTextEdit::NoWrap);

    // Crear el área lateral para los números de línea
    areaLineas = new QWidget(this);
    areaLineas->setFixedWidth(anchoAreaLineas());

    // Conectar señales
    connect(this, &QPlainTextEdit::blockCountChanged, this, &EditorCodigo::actualizarAreaLineas);
    connect(this, &QPlainTextEdit::updateRequest, areaLineas, [this](const QRect &rect, int dy) {
        if(dy)
            areaLineas->scroll(0, dy);
        else
            areaLineas->update(0, rect.y(), areaLineas->width(), rect.height());
    });
    connect(this, &QPlainTextEdit::cursorPositionChanged, this, &EditorCodigo::actualizarCursor);

    // Fondo del área lateral
    areaLineas->setStyleSheet("background-color:#f0f0f0;");
}

void EditorCodigo::resizeEvent(QResizeEvent *event)
{
    QPlainTextEdit::resizeEvent(event);

    QRect cr = contentsRect();
    areaLineas->setGeometry(QRect(cr.left(), cr.top(), anchoAreaLineas(), cr.height()));
}

int EditorCodigo::anchoAreaLineas()
{
    int digits = QString::number(blockCount()).length();
    int space = 3 + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;
    return space;
}

void EditorCodigo::pintarAreaLineas(QPaintEvent *event)
{
    QPainter painter(areaLineas);
    painter.fillRect(event->rect(), Qt::lightGray);

    QTextBlock block = firstVisibleBlock();
    int blockNumber = block.blockNumber();
    int top = (int) blockBoundingGeometry(block).translated(contentOffset()).top();
    int bottom = top + (int) blockBoundingRect(block).height();

    while (block.isValid() && top <= event->rect().bottom()) {
        if (block.isVisible() && bottom >= event->rect().top()) {
            QString number = QString::number(blockNumber + 1);
            painter.setPen(Qt::black);
            painter.drawText(0, top, areaLineas->width(), fontMetrics().height(),
                             Qt::AlignRight, number);
        }

        block = block.next();
        top = bottom;
        bottom = top + (int) blockBoundingRect(block).height();
        ++blockNumber;
    }
}

void EditorCodigo::actualizarAreaLineas(int /*newBlockCount*/)
{
    areaLineas->setFixedWidth(anchoAreaLineas());
    areaLineas->update();
}

void EditorCodigo::actualizarCursor()
{
    // Aquí puedes emitir señal para barra de estado o actualizar línea/columna
}

class AreaLineas : public QWidget
{
public:
    AreaLineas(EditorCodigo *editor) : QWidget(editor), codeEditor(editor) {}
protected:
    void paintEvent(QPaintEvent *event) override {
        codeEditor->pintarAreaLineas(event);
    }
private:
    EditorCodigo *codeEditor;
};

int EditorCodigo::lineaActual() const
{
    return textCursor().blockNumber() + 1; // +1 porque empieza en 0
}

int EditorCodigo::columnaActual() const
{
    return textCursor().positionInBlock() + 1; // +1 para que sea humano-legible
}
