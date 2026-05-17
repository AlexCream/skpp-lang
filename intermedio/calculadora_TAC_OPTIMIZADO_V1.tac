START
ACTIVO = true

begin_func SUMA
return X + Y
end_func SUMA

begin_func RESTA
return X - Y
end_func RESTA

begin_func MULTIPLICACION
return X * Y
end_func MULTIPLICACION

begin_func DIVISION
return X / Y
end_func DIVISION

begin_func RAIZ
GUESS = X / 2.000000
NEWGUESS = 0.000000
DIFF = 1.000000

L0:
t5 = DIFF > 0.000001
ifFalse t5 goto L1
t6 = X / GUESS
t7 = GUESS + t6
NEWGUESS = t7 / 2.000000 
DIFF = NEWGUESS - GUESS
t10 = DIFF < 0.000000
ifFalse t10 goto L3
DIFF = - DIFF

L3:
GUESS = NEWGUESS
goto L0

L1:
return GUESS
end_func RAIZ

begin_func LN
t12 = X - 1.000000
t13 = X + 1.000000
U = t12 / t13
U2 = U * U
TERM = U
SUMA = U
DIVISOR = 1.000000

L4:
t16 = DIVISOR < 59.000000
ifFalse t16 goto L5 
DIVISOR = DIVISOR + 2.000000
TERM = TERM * U2
t19 = TERM / DIVISOR
SUMA = SUMA + t19
goto L4

L5:
return SUMA * 2.000000
end_func LN

begin_func EXPONENCIAL
SUMA = 1.000000
TERM = 1.000000
K = 1

L6:
t22 = K <= 20
ifFalse t22 goto L7
TERM = TERM * X
TERM = TERM / K 
SUMA = SUMA + TERM
K = K + 1
goto L6

L7:
return SUMA
end_func EXPONENCIAL

begin_func POTENCIA
param BASE
call t27, LN
t28 = EXP * t27
param t28
call t29, EXPONENCIAL
return t29
end_func POTENCIA

begin_func SENO
TERM = X
SUMA = X
X2 = X * X
K = 2

L8:
t31 = K <= 40
ifFalse t31 goto L9
t32 = - TERM
TERM = t32 * X2
t34 = K + 1
t35 = K * t34
TERM = TERM / t35
SUMA = SUMA + TERM
K = K + 2
goto L8

L9:
return SUMA
end_func SENO

begin_func COSENO
TERM = 1.000000
SUMA = 1.000000 
X2 = X * X
K = 1

L10:
t40 = K <= 39
ifFalse t40 goto L11
t41 = - TERM
TERM = t41 * X2
t43 = K + 1
t44 = K * t43
TERM = TERM / t44
SUMA = SUMA + TERM
K = K + 2
goto L10

L11:
return SUMA
end_func COSENO

begin_func TANGENTE
param X
call t48, SENO
param X
call t49, COSENO
return t48 / t49
end_func TANGENTE

begin_func SECANTE
param X
call t51, COSENO
return 1.000000 / t51
end_func SECANTE

begin_func COSECANTE
param X
call t53, SENO
return 1.000000 / t53
end_func COSECANTE

begin_func COTANGENTE
param X
call t55, COSENO
param X
call t56, SENO
return t55 / t56
end_func COTANGENTE

begin_func MENU
print "Seleccionar alguna de las opciones"
print "1.-Calculadora basica"
print "2.-Calculadora trigonometrica"
print "3.-Salir"
scan SELECT
return SELECT
end_func MENU

begin_func MENU_CALCULADORA_BASICA
print "1.-Suma"
print "2.-Resta"
print "3.-Multiplicacion"
print "4.-Division"
print "5.-Raiz"
print "6.-Potencia"
print "7.-Exponencial"
print "8.-Logaritmo natural"
scan SELECT
return SELECT
end_func MENU_CALCULADORA_BASICA

begin_func MENU_CALCULADORA_TRIGONOMETRICA
print "1.-Seno"
print "2.-Coseno"
print "3.-Tangente"
print "4.-Secante"
print "5.-Cosecante"
print "6.-Cotangente"
scan SELECT
return SELECT
end_func MENU_CALCULADORA_TRIGONOMETRICA

begin_func PROGRAMA
call SELECT, MENU
t59 = SELECT == 3
ifFalse t59 goto L13
ACTIVO = false

L13:
t60 = SELECT == 1
ifFalse t60 goto L15
call t61, MENU_CALCULADORA_BASICA
OP = t61
t62 = OP == 1
t63 = OP == 2
t64 = OP == 3
t65 = OP == 4
t66 = OP == 6
t67 = t65 || t66
t68 = t64 || t67
t69 = t63 || t68
t70 = t62 || t69
ifFalse t70 goto L17
print "Ingrese valor 1:"
scan X
print "Ingrese valor 2:"
scan Y
t71 = OP == 1
ifFalse t71 goto L19
t72 = "La suma de " + X
t73 = t72 + " y "
t74 = t73 + Y
t75 = t74 + " es "
param X
param Y
call t76, SUMA
t77 = t75 + t76
print t77
goto L17

L19:
t78 = OP == 2
ifFalse t78 goto L20
t79 = "La resta de " + X
t80 = t79 + " y "
t81 = t80 + Y
t82 = t81 + " es "
param X
param Y
call t83, RESTA
t84 = t82 + t83
print t84
goto L17

L20:
t85 = OP == 3
ifFalse t85 goto L21
t86 = "La multiplicacion de " + X
t87 = t86 + " y "
t88 = t87 + Y
t89 = t88 + " es "
param X
param Y
call t90, MULTIPLICACION
t91 = t89 + t90
print t91
goto L17

L21:
t92 = OP == 4
ifFalse t92 goto L22
t93 = "La division de " + X
t94 = t93 + " y "
t95 = t94 + Y
t96 = t95 + " es "
param X
param Y
call t97, DIVISION
t98 = t96 + t97
print t98
goto L17

L22:
t99 = OP == 6
ifFalse t99 goto L17
t100 = "La potencia de " + X
t101 = t100 + "^"
t102 = t101 + Y
t103 = t102 + " es "
param X
param Y
call t104, POTENCIA
t105 = t103 + t104
print t105
goto L17

L17:
t106 = OP == 5
t107 = OP == 7
t108 = OP == 8
t109 = t107 || t108
t110 = t106 || t109
ifFalse t110 goto L15
print "Ingrese el valor:"
scan X
t111 = OP == 5
ifFalse t111 goto L27
t112 = "La raiz cuadrada de " + X
t113 = t112 + " es "
param X
call t114, RAIZ
t115 = t113 + t114
print t115
goto L15

L27:
t116 = OP == 7
ifFalse t116 goto L28
t117 = "e^" + X
t118 = t117 + " = "
param X
call t119, EXPONENCIAL
t120 = t118 + t119
print t120
goto L15

L28:
t121 = OP == 8
ifFalse t121 goto L15
t122 = "ln(" + X
t123 = t122 + ") = "
param X
call t124, LN
t125 = t123 + t124
print t125
goto L15

L15:
t126 = SELECT == 2
ifFalse t126 goto L31
call t127, MENU_CALCULADORA_TRIGONOMETRICA
OP = t127
print "Ingrese el valor en radianes:"
scan X
t128 = OP == 1
ifFalse t128 goto L33
t129 = "sen(" + X
t130 = t129 + ") = "
param X
call t131, SENO
t132 = t130 + t131
print t132
goto L31

L33:
t133 = OP == 2
ifFalse t133 goto L34
t134 = "cos(" + X
t135 = t134 + ") = "
param X
call t136, COSENO
t137 = t135 + t136
print t137
goto L31

L34:
t138 = OP == 3
ifFalse t138 goto L35
t139 = "tan(" + X
t140 = t139 + ") = "
param X
call t141, TANGENTE
t142 = t140 + t141
print t142
goto L31

L35:
t143 = OP == 4
ifFalse t143 goto L36
t144 = "sec(" + X
t145 = t144 + ") = "
param X
call t146, SECANTE
t147 = t145 + t146
print t147
goto L31

L36:
t148 = OP == 5
ifFalse t148 goto L37
t149 = "csc(" + X
t150 = t149 + ") = "
param X
call t151, COSECANTE
t152 = t150 + t151
print t152
goto L31

L37:
t153 = OP == 6
ifFalse t153 goto L31
t154 = "cot(" + X
t155 = t154 + ") = "
param X
call t156, COTANGENTE
t157 = t155 + t156
print t157
goto L31

L31:
end_func PROGRAMA

L39:
call t158, PROGRAMA
if ACTIVO goto L39
END