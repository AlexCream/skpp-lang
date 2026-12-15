#ifndef SYNTAXHIGHLIGHTER_H
#define SYNTAXHIGHLIGHTER_H

#include <QSyntaxHighlighter>
#include <QTextCharFormat>
#include <QRegularExpression>
#include <QMap>

class SyntaxHighlighter : public QSyntaxHighlighter
{
    Q_OBJECT

public:

    enum Categoria {
        GENERAL = 0,
        RESERVADAS,
        COMENTARIOS,
        CADENAS,
        IDENTIFICADORES,
        ENTEROS,
        FLOTANTES,
        SIGNOS,
        FUNCIONES,
        ESTRUCTURAS,
        TIPOSDEDATOS,
        ESTRUCTURASBASICAS,
        PROTECCION,
        CATEGORIA_TOTAL
    };

    explicit SyntaxHighlighter(QTextDocument *parent = nullptr);

    void setColor(Categoria cat, QColor color);

    // Devuelve el color actual de la categoría (o QColor() si inválida)
    QColor getColor(Categoria cat) const;


protected:
    void highlightBlock(const QString &text) override;

private:
    QTextCharFormat formatos[CATEGORIA_TOTAL];
    QColor colores[CATEGORIA_TOTAL];

    QStringList palabrasReservadas;
    QStringList funciones;
    QStringList estructuras;
    QStringList tiposDeDatos;
    QStringList estructurasBasicas;
    QStringList estadoProteccion;
};

#endif // SYNTAXHIGHLIGHTER_H

