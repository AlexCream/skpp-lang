#ifndef EDITORCODIGO_H
#define EDITORCODIGO_H
#include <QPlainTextEdit>
#include <QWidget>
#include <QTextBlock>

class EditorCodigo : public QPlainTextEdit
{
    Q_OBJECT

public:
    explicit EditorCodigo(QWidget *parent = nullptr); // Constructor

    // Método para obtener la posición actual del cursor
    int lineaActual() const;
    int columnaActual() const;

protected:
    void resizeEvent(QResizeEvent *event) override; // Para ajustar el área de números de línea

private slots:
    void actualizarAreaLineas(int /* newBlockCount */);
    void actualizarCursor(); // Slot para actualizar línea/columna al mover cursor

protected:
    QWidget *areaLineas; // Widget lateral donde se dibujan los números
    int anchoAreaLineas(); // Calcula ancho necesario para los números
    void pintarAreaLineas(QPaintEvent *event); // Dibujar los números de línea
};

#endif // EDITORCODIGO_H
