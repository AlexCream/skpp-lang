#ifndef EDITORTEXTO_H
#define EDITORTEXTO_H

#include <QObject>
#include <QString>
#include <QPlainTextEdit>
#include <QLabel>
#include "syntaxhighlighter.h"

class EditorTexto : public QObject
{
    Q_OBJECT

public:
    explicit EditorTexto(QPlainTextEdit *editor,
                         QLabel *m_labelNombre,
                         QLabel *labelPosicion,
                         QString rutaTrabajo,
                         QObject *parent = nullptr);

    bool nuevo();
    bool abrir();
    bool guardar();
    bool guardarComo();
    bool maybeSave();
    QString fileName() const;

    void aplicarFuente(const QFont &fuente);  // NUEVO
    void setRutaTrabajo(const QString &ruta); // NUEVO


private:
    QPlainTextEdit *m_editor;
    QLabel *m_labelNombre;
    QLabel *m_labelPosicion;
    QString curFile;

    QString rutaTrabajo;   // ← RUTA DE TRABAJO

    SyntaxHighlighter *highlighter;

    bool saveFile();
private slots:
    void documentoModificado();
    void actualizarPosicionCursor();

public slots:
    void setColor(int categoria, QColor color);
};

#endif // EDITORTEXTO_H



