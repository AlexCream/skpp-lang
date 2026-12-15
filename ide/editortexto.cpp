#include "editortexto.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QTextDocument>
#include <QFileInfo>

EditorTexto::EditorTexto(QPlainTextEdit *editor,
                         QLabel *labelNombre,
                         QLabel *labelPosicion,
                         QString rutaTrabajoInicial,
                         QObject *parent)
    : QObject(parent),
    m_editor(editor),
    m_labelNombre(labelNombre),
    m_labelPosicion(labelPosicion),
    rutaTrabajo(rutaTrabajoInicial)

{
    highlighter = new SyntaxHighlighter(m_editor->document());

    connect(m_editor->document(), &QTextDocument::modificationChanged,
            this, &EditorTexto::documentoModificado);

    connect(m_editor, &QPlainTextEdit::cursorPositionChanged,
            this, &EditorTexto::actualizarPosicionCursor);
}

void EditorTexto::setRutaTrabajo(const QString &ruta)
{
    rutaTrabajo = ruta;
}

void EditorTexto::aplicarFuente(const QFont &fuente)
{
    m_editor->setFont(fuente);
}

QString EditorTexto::fileName() const
{
    return curFile;
}

void EditorTexto::actualizarPosicionCursor()
{
    if (!m_labelPosicion)
        return;

    QTextCursor cursor = m_editor->textCursor();
    int fila = cursor.blockNumber() + 1;
    int columna = cursor.positionInBlock() + 1;

    m_labelPosicion->setText(QString("R, %1 : C, %2").arg(fila).arg(columna));
}

void EditorTexto::documentoModificado()
{
    if (curFile.isEmpty()) {
        m_labelNombre->setText("*Sin título*");
    } else {
        QString baseName = QFileInfo(curFile).fileName();
        m_labelNombre->setText(
            m_editor->document()->isModified() ? "*" + baseName + "*" : baseName
            );
    }
}

bool EditorTexto::nuevo()
{
    if (maybeSave()) {
        m_editor->clear();
        curFile.clear();
        m_labelNombre->setText("Sin título");
        m_editor->document()->setModified(false);
        return true;
    }
    return false;
}

bool EditorTexto::abrir()
{
    if (!maybeSave())
        return false;

    QString fileName = QFileDialog::getOpenFileName(
        nullptr,
        "Abrir archivo",
        rutaTrabajo,   // ← USA LA RUTA DE TRABAJO
        "Text Files (*.txt);;All Files (*.*)");

    if (fileName.isEmpty())
        return false;

    QFile file(fileName);
    if (file.open(QFile::ReadOnly)) {
        m_editor->setPlainText(file.readAll());
        curFile = fileName;
        m_editor->document()->setModified(false);
        m_labelNombre->setText(QFileInfo(curFile).fileName());
        return true;
    }

    QMessageBox::warning(nullptr, "Error", "No se pudo abrir el archivo.");
    return false;
}

bool EditorTexto::guardar()
{
    return curFile.isEmpty() ? guardarComo() : saveFile();
}

bool EditorTexto::guardarComo()
{
    QString fileName = QFileDialog::getSaveFileName(
        nullptr,
        "Guardar como",
        rutaTrabajo,      // ← USA LA RUTA DE TRABAJO
        "Text Files (*.txt);;All Files (*.*)");

    if (fileName.isEmpty())
        return false;

    curFile = fileName;
    return saveFile();
}

bool EditorTexto::saveFile()
{
    QFile file(curFile);
    if (!file.open(QFile::WriteOnly))
        return false;

    file.write(m_editor->toPlainText().toUtf8());

    m_editor->document()->setModified(false);
    m_labelNombre->setText(QFileInfo(curFile).fileName());
    return true;
}

bool EditorTexto::maybeSave()
{
    if (!m_editor->document()->isModified())
        return true;

    QMessageBox::StandardButton ret =
        QMessageBox::warning(nullptr,
                             "Editor de Texto",
                             "El documento fue modificado. ¿Guardar cambios?",
                             QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);

    if (ret == QMessageBox::Yes)
        return guardar();
    if (ret == QMessageBox::Cancel)
        return false;

    return true;
}

void EditorTexto::setColor(int categoria, QColor color)
{
    if (!highlighter) return;

    highlighter->setColor(static_cast<SyntaxHighlighter::Categoria>(categoria), color);
}






