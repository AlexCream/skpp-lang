#include "syntaxhighlighter.h"

SyntaxHighlighter::SyntaxHighlighter(QTextDocument *parent)
    : QSyntaxHighlighter(parent)
{
    // Colores default
    colores[GENERAL]           = Qt::black;
    colores[RESERVADAS]        = Qt::blue;
    colores[COMENTARIOS]       = Qt::darkGreen;
    colores[CADENAS]           = Qt::red;
    colores[IDENTIFICADORES]   = Qt::darkCyan;
    colores[ENTEROS]           = Qt::magenta;
    colores[FLOTANTES]         = Qt::yellow;
    colores[SIGNOS]            = Qt::gray;

    // Nuevos colores únicos sin repetir
    colores[FUNCIONES]         = Qt::darkYellow;     // no usado antes
    colores[ESTRUCTURAS]       = Qt::darkMagenta;    // diferente de magenta
    colores[TIPOSDEDATOS]       = Qt::darkBlue;       // distinto de blue
    colores[ESTRUCTURASBASICAS]= Qt::darkRed;        // distinto de red
    colores[PROTECCION]        = Qt::darkGray;       // distinto de gray


    // Asignar colores a los formatos
    for (int i = 0; i < CATEGORIA_TOTAL; i++)
        formatos[i].setForeground(colores[i]);

    // Lista de palabras reservadas
    // palabrasReservadas = {
    //     "if","else","while","for","return","int","float","double",
    //     "char","void","class","struct","public","private","protected"
    // };
    palabrasReservadas = {
        "funk","metx","if", "else", "while","do", "for", "return", "int", "float", "double",
        "char", "void", "class", "struct", "public", "private", "protected","switch","case","default",
        "break"
    };

    funciones = {
        "funk", "return", "void"
    };

    estructuras = {
        "class", "struct"
    };

    tiposDeDatos = {
        "int", "float", "double", "char", "string"
    };

    estructurasBasicas = {
        "if", "else", "while", "do", "for", "switch", "case", "default", "break"
    };

    estadoProteccion = {
        "public", "private", "protected"
    };
}

void SyntaxHighlighter::setColor(Categoria cat, QColor color)
{
    colores[cat] = color;
    formatos[cat].setForeground(color);
    rehighlight();
}

void SyntaxHighlighter::highlightBlock(const QString &text)
{

    static bool dentro = false;
    QRegularExpression inicio("/\\*");
    QRegularExpression fin("\\*/");

    if (dentro)
    {
        int posFin = text.indexOf(fin);
        int len = (posFin < 0 ? text.length() : posFin + 2);
        setFormat(0, len, formatos[COMENTARIOS]);
        dentro = (posFin < 0);
        if (posFin >= 0) return;
    }

    int posIni = text.indexOf(inicio);
    if (posIni >= 0)
    {
        int posFin = text.indexOf(fin, posIni + 2);
        int len = (posFin < 0 ? text.length() - posIni : posFin - posIni + 2);
        setFormat(posIni, len, formatos[COMENTARIOS]);
        dentro = (posFin < 0);
    }


    QRegularExpression regComLine("//[^\n]*");
    auto com = regComLine.match(text);
    if (com.hasMatch())
        setFormat(com.capturedStart(), com.capturedLength(), formatos[COMENTARIOS]);

    QRegularExpression regIdentificador("\\b[a-Z]+\\b");
    auto ids = regIdentificador.globalMatch(text);
    while (ids.hasNext()) {
        auto m = ids.next();
        setFormat(m.capturedStart(), m.capturedLength(), formatos[IDENTIFICADORES]);
    }

    QRegularExpression regCadena("\".*?\"");
    auto cadenas = regCadena.globalMatch(text);
    while (cadenas.hasNext()) {
        auto m = cadenas.next();
        setFormat(m.capturedStart(), m.capturedLength(), formatos[CADENAS]);
    }

    ///////////
    for (const QString &p : funciones)
    {
        QRegularExpression re("\\b" + QRegularExpression::escape(p) + "\\b");
        auto matches = re.globalMatch(text);

        while (matches.hasNext()) {
            auto m = matches.next();
            setFormat(m.capturedStart(), m.capturedLength(), formatos[FUNCIONES]);
        }
    }
    for (const QString &p : estructuras)
    {
        QRegularExpression re("\\b" + QRegularExpression::escape(p) + "\\b");
        auto matches = re.globalMatch(text);

        while (matches.hasNext()) {
            auto m = matches.next();
            setFormat(m.capturedStart(), m.capturedLength(), formatos[ESTRUCTURAS]);
        }
    }

    for (const QString &p : tiposDeDatos)
    {
        QRegularExpression re("\\b" + QRegularExpression::escape(p) + "\\b");
        auto matches = re.globalMatch(text);

        while (matches.hasNext()) {
            auto m = matches.next();
            setFormat(m.capturedStart(), m.capturedLength(), formatos[TIPOSDEDATOS]);
        }
    }
    for (const QString &p : estructurasBasicas)
    {
        QRegularExpression re("\\b" + QRegularExpression::escape(p) + "\\b");
        auto matches = re.globalMatch(text);

        while (matches.hasNext()) {
            auto m = matches.next();
            setFormat(m.capturedStart(), m.capturedLength(), formatos[ESTRUCTURASBASICAS]);
        }
    }
    for (const QString &p : estadoProteccion)
    {
        QRegularExpression re("\\b" + QRegularExpression::escape(p) + "\\b");
        auto matches = re.globalMatch(text);

        while (matches.hasNext()) {
            auto m = matches.next();
            setFormat(m.capturedStart(), m.capturedLength(), formatos[PROTECCION]);
        }
    }
    ////////

    QRegularExpression regEntero("\\b[0-9]+\\b");
    auto enteros = regEntero.globalMatch(text);
    while (enteros.hasNext()) {
        auto m = enteros.next();
        setFormat(m.capturedStart(), m.capturedLength(), formatos[ENTEROS]);
    }


    QRegularExpression regFloat("\\b[0-9]+\\.[0-9]+\\b");
    auto floats = regFloat.globalMatch(text);
    while (floats.hasNext()) {
        auto m = floats.next();
        setFormat(m.capturedStart(), m.capturedLength(), formatos[FLOTANTES]);
    }


    QRegularExpression regSignos("[\\+\\-\\*/=<>\\!\\(\\)\\{\\}\\[\\];:,]");
    auto signos = regSignos.globalMatch(text);
    while (signos.hasNext()) {
        auto m = signos.next();
        setFormat(m.capturedStart(), m.capturedLength(), formatos[SIGNOS]);
    }
}

QColor SyntaxHighlighter::getColor(Categoria cat) const
{
    if (cat < 0 || cat >= CATEGORIA_TOTAL)
        return QColor(); // inválido

    return colores[cat];
}


