.data
    # LN 2 : ACTIVO = true
    ACTIVO:  .word 1
    # CONSTANTES ENSAMBLADOR
    false: .word 0
    true: .word 1
    scan: .space 32
    newline: .asciiz "\n"
    # VARIABLES Y CONSTANTES PARA SUMA
    f_SUMA_param_X: .float 0.000000
    f_SUMA_param_Y: .float 0.000000
    # VARIABLES Y CONSTANTES PARA RESTA
    f_RESTA_param_X: .float 0.000000
    f_RESTA_param_Y: .float 0.000000
    # VARIABLES Y CONSTANTES PARA MULTIPLICACION
    f_MULTIPLICACION_param_X: .float 0.000000
    f_MULTIPLICACION_param_Y: .float 0.000000
    # VARIABLES Y CONSTANTES PARA DIVISION
    f_DIVISION_param_X: .float 0.000000
    f_DIVISION_param_Y: .float 0.000000
    # VARIABLES Y CONSTANTES PARA RAIZ
    f_RAIZ_param_X: .float 0.0
    f_RAIZ_var_GUESS: .float 0.0
    f_RAIZ_var_NEWGUESS: .float 0.0
    f_RAIZ_var_DIFF: .float 0.0
    f_RAIZ_const_1: .float 2.0
    f_RAIZ_const_2: .float 0.0
    f_RAIZ_const_3: .float 1.0
    f_RAIZ_const_4: .float 0.000001
    f_RAIZ_const_5: .float 2.0
    f_RAIZ_const_6: .float 0.000000
    # VARIABLES Y CONSTANTES PARA LN
    f_LN_param_X: .float 0.0
    f_LN_var_U: .float 0.0    
    f_LN_var_U2: .float 0.0  
    f_LN_var_TERM: .float 0.0
    f_LN_var_SUMA: .float 0.0
    f_LN_var_DIVISOR: .float 0.0
    f_LN_const_1: .float 1.000000
    f_LN_const_2: .float 1.000000
    f_LN_const_3: .float 1.000000
    f_LN_const_4: .float 59.000000
    f_LN_const_5: .float 2.000000
    f_LN_const_6: .float 2.000000
    t12: .float 0.0
    t13: .float 0.0
    t19: .float 0.0
    # VARIABLES Y CONSTANTES PARA EXPONENCIAL
    f_EXPONENCIAL_param_X: .float 0.000000
    f_EXPONENCIAL_var_SUMA: .float 0.000000
    f_EXPONENCIAL_var_TERM: .float 0.000000
    f_EXPONENCIAL_var_K: .word 0	
    f_EXPONENCIAL_const_1: .float 1.000000
    f_EXPONENCIAL_const_2: .float 1.000000
    f_EXPONENCIAL_const_3: .word 1
    f_EXPONENCIAL_const_4: .word 20
    f_EXPONENCIAL_const_5: .word 1
    # VARIABLES Y CONSTANTES PARA MENU
    f_MENU_const_1: .asciiz "Seleccionar alguna de las opciones"
    f_MENU_const_2: .asciiz "1.-Calculadora basica"
    f_MENU_const_3: .asciiz "2.-Calculadora trigonometrica"
    f_MENU_const_4: .asciiz "3.-Salir"
    f_MENU_var_SELECT: .word 0
    # VARIABLES Y CONSTANTES PARA MENU_CALCULADORA_BASICA
    f_MENU_CALCULADORA_BASICA_const_1: .asciiz "1.-Suma"
    f_MENU_CALCULADORA_BASICA_const_2: .asciiz "2.-Resta"
    f_MENU_CALCULADORA_BASICA_const_3: .asciiz "3.-Multiplicacion"
    f_MENU_CALCULADORA_BASICA_const_4: .asciiz "4.-Division"
    f_MENU_CALCULADORA_BASICA_const_5: .asciiz "5.-Raiz"
    f_MENU_CALCULADORA_BASICA_const_6: .asciiz "6.-Potencia"
    f_MENU_CALCULADORA_BASICA_const_7: .asciiz "7.-Exponencial"
    f_MENU_CALCULADORA_BASICA_const_8: .asciiz "8.-Logaritmo natural"
    f_MENU_CALCULADORA_BASICA_var_SELECT: .word 0
    # VARIABLES Y CONSTANTES PARA POTENCIA
    f_POTENCIA_param_BASE: .float 0.0
    f_POTENCIA_param_EXP: .float 0.0
    t27: .float 0.0
    t29: .float 0.0
    # VARIABLES Y CONSTANTES PARA PROGRAMA
    f_PROGRAMA_const_1: .word 3
    f_PROGRAMA_const_2: .word 1
    f_PROGRAMA_const_3: .word 1
    f_PROGRAMA_const_4: .word 2
    f_PROGRAMA_const_5: .word 3
    f_PROGRAMA_const_6: .word 4
    f_PROGRAMA_const_7: .word 6
    f_PROGRAMA_const_8: .asciiz "Ingrese valor 1:"
    f_PROGRAMA_const_9: .asciiz "Ingrese valor 2:"
    f_PROGRAMA_const_10: .word 1
    f_PROGRAMA_const_11: .asciiz "La suma de "
    f_PROGRAMA_const_12: .asciiz " y "
    f_PROGRAMA_const_13: .asciiz " es "
    f_PROGRAMA_const_14: .word 2
    f_PROGRAMA_const_15: .asciiz "La resta de "
    f_PROGRAMA_const_16: .asciiz " y "
    f_PROGRAMA_const_17: .asciiz " es "
    f_PROGRAMA_const_18: .word 3
    f_PROGRAMA_const_19: .asciiz "La multiplicacion de "
    f_PROGRAMA_const_20: .asciiz " y "
    f_PROGRAMA_const_21: .asciiz " es "
    f_PROGRAMA_const_22: .word 4
    f_PROGRAMA_const_23: .asciiz "La division de "
    f_PROGRAMA_const_24: .asciiz " y "
    f_PROGRAMA_const_25: .asciiz " es "
    f_PROGRAMA_const_26: .word 6
    f_PROGRAMA_const_27: .asciiz "La potencia de "
    f_PROGRAMA_const_28: .asciiz "^"
    f_PROGRAMA_const_29: .asciiz " es "
    f_PROGRAMA_var_X: .float 0
    f_PROGRAMA_var_Y: .float 0
    f_PROGRAMA_var_OP: .word 0
    f_PROGRAMA_var_SELECT: .word 0
    TEST_1:  .float 2.0
    TEST_2:   .float 5.0
    # VARIABLES Y CONSTANTES PARA SENO
    f_SENO_param_X: .float 0.0
    f_SENO_var_TERM: .float 0.0
    f_SENO_var_SUMA: .float 0.0
    f_SENO_var_X2: .float 0.0
    f_SENO_var_K: .word 0
    f_SENO_const_1: .word 2
    f_SENO_const_2: .word 40
    f_SENO_const_3: .word 1
    f_SENO_const_4: .word 2
    t32: .float 0.0
    t34: .word 0
    t35: .word 0
    # VARIABLES Y CONSTANTES PARA COSENO
    f_COSENO_param_X: .float 0.0
    f_COSENO_var_TERM: .float 0.0
    f_COSENO_var_SUMA: .float 0.0
    f_COSENO_var_X2: .float 0.0
    f_COSENO_var_K: .word 0
    f_COSENO_const_1: .float 1.0
    f_COSENO_const_2: .float 1.0
    f_COSENO_const_3: .word 1
    f_COSENO_const_4: .word 39
    f_COSENO_const_5: .word 1
    f_COSENO_const_6: .word 2
    t41: .float 0.0
    t43: .word 0
    t44: .word 0
    # VARIABLES Y CONSTANTES PARA TANGENTE
    f_TANGENTE_param_X: .float 0.0
    t48: .float 0.0
    t49: .float 0.0
    # VARIABLES Y CONSTANTES PARA SECANTE
    f_SECANTE_param_X: .float 0.0
    f_SECANTE_const_1: .float 1.0
    t51: .float 0.0
    # VARIABLES Y CONSTANTES PARA COSECANTE
    f_COSECANTE_param_X: .float 0.0
    f_COSECANTE_const_1: .float 1.0
    t53: .float 0.0
    # VARIABLES Y CONSTANTES PARA COTANGENTE
    f_COTANGENTE_param_X: .float 0.0
    t55: .float 0.0
    t56: .float 0.0
    # VARIABLES Y CONSTANTES PARA MENU_CALCULADORA_TRIGONOMETRICA
    f_MENU_CALCULADORA_TRIGONOMETRICA_const_1: .asciiz "1.-Seno"
    f_MENU_CALCULADORA_TRIGONOMETRICA_const_2: .asciiz "2.-Coseno"
    f_MENU_CALCULADORA_TRIGONOMETRICA_const_3: .asciiz "3.-Tangente"
    f_MENU_CALCULADORA_TRIGONOMETRICA_const_4: .asciiz "4.-Secante"
    f_MENU_CALCULADORA_TRIGONOMETRICA_const_5: .asciiz "5.-Cosecante"
    f_MENU_CALCULADORA_TRIGONOMETRICA_const_6: .asciiz "6.-Cotangente"
    f_MENU_CALCULADORA_TRIGONOMETRICA_var_SELECT: .word 0
    # CONSTANTES ADICIONALES PARA PROGRAMA
    f_PROGRAMA_const_30: .word 5
    f_PROGRAMA_const_31: .asciiz "Ingrese el valor:"
    f_PROGRAMA_const_32: .asciiz "La raiz cuadrada de "
    f_PROGRAMA_const_33: .asciiz " es "
    f_PROGRAMA_const_34: .word 7
    f_PROGRAMA_const_35: .asciiz "e^"
    f_PROGRAMA_const_36: .asciiz " = "
    f_PROGRAMA_const_37: .word 8
    f_PROGRAMA_const_38: .asciiz "ln("
    f_PROGRAMA_const_39: .asciiz ") = "
    f_PROGRAMA_const_40: .asciiz "Ingrese el valor en radianes:"
    f_PROGRAMA_const_41: .asciiz "sen("
    f_PROGRAMA_const_42: .asciiz "cos("
    f_PROGRAMA_const_43: .asciiz "tan("
    f_PROGRAMA_const_44: .asciiz "sec("
    f_PROGRAMA_const_45: .asciiz "csc("
    f_PROGRAMA_const_46: .asciiz "cot("
.text
.globl main

main:
    # El programa siempre arranca llamando a la función PROGRAMA
    # jal FUNCTION_PROGRAMA
    # L39:
    L39:
    # call t158, PROGRAMA
    jal FUNCTION_PROGRAMA
    #jal FUNCTION_PROGRAMA
    #if ACTIVO goto L39
    lw  $t0, ACTIVO
    bnez $t0, L39         
    # Terminar el programa limpiamente (Syscall 10)
    li $v0, 10
    syscall
    
# begin_func SUMA
FUNCTION_SUMA:
# return X + Y
    l.s $f1, f_SUMA_param_X
    l.s $f2, f_SUMA_param_Y
    add.s $f0, $f1, $f2
# end_func SUMA
jr $ra
    
# begin_func RESTA
FUNCTION_RESTA:
# return X - Y
    l.s $f1, f_RESTA_param_X            
    l.s $f2, f_RESTA_param_Y            
    sub.s $f0, $f1, $f2   
# end_func RESTA
jr $ra    

# begin_func MULTIPLICACION
FUNCTION_MULTIPLICACION:
# return X * Y
    l.s $f1, f_MULTIPLICACION_param_X            
    l.s $f2, f_MULTIPLICACION_param_Y    
    mul.s $f0, $f1, $f2
# end_func MULTIPLICACION
jr $ra

# begin_func DIVISION
FUNCTION_DIVISION:
# return X / Y
    l.s $f1, f_DIVISION_param_X            
    l.s $f2, f_DIVISION_param_Y    
    div.s $f0, $f1, $f2
# end_func DIVISION
jr $ra

# begin_func RAIZ
FUNCTION_RAIZ:
# GUESS = X / 2.000000
    l.s $f1, f_RAIZ_param_X
    l.s $f2, f_RAIZ_const_1
    div.s $f0, $f1, $f2
    s.s $f0, f_RAIZ_var_GUESS
# NEWGUESS = 0.000000
    l.s $f0, f_RAIZ_const_2
    s.s $f0, f_RAIZ_var_NEWGUESS
# DIFF = 1.000000    
    l.s $f0, f_RAIZ_const_3
    s.s $f0, f_RAIZ_var_DIFF
# L0:
    L0:
# t5 = DIFF > 0.000001
# ifFalse t5 goto L1
    l.s $f1, f_RAIZ_var_DIFF
    l.s $f2, f_RAIZ_const_4
    c.lt.s $f2, $f1
    bc1f L1
# t6 = X / GUESS
    l.s $f1, f_RAIZ_param_X
    l.s $f2, f_RAIZ_var_GUESS    
    div.s $f0, $f1, $f2
# t7 = GUESS + t6
    l.s $f1, f_RAIZ_var_GUESS
    add.s $f3, $f1, $f0
# NEWGUESS = t7 / 2.000000
    l.s $f2,  f_RAIZ_const_5
    div.s $f0, $f3, $f2
    s.s $f0, f_RAIZ_var_NEWGUESS
# DIFF = NEWGUESS - GUESS
    l.s $f1, f_RAIZ_var_NEWGUESS
    l.s $f2, f_RAIZ_var_GUESS
    sub.s $f0, $f1, $f2
    s.s $f0, f_RAIZ_var_DIFF
# #t10 = DIFF < 0.000000
# ifFalse t10 goto L3
    l.s $f1, f_RAIZ_var_DIFF
    l.s $f2, f_RAIZ_const_6
    c.lt.s $f1, $f2
    bc1f L3 
# DIFF = - DIFF
    l.s $f1, f_RAIZ_var_DIFF
    neg.s $f0, $f1
    s.s $f0, f_RAIZ_var_DIFF
# L3:
    L3:
# GUESS = NEWGUESS
    l.s $f1, f_RAIZ_var_NEWGUESS
    s.s $f1, f_RAIZ_var_GUESS
# goto L0
    j L0
# L1:
    L1:
# return GUESS
    l.s $f0, f_RAIZ_var_GUESS
# end_func RAIZ
jr $ra

# begin_func LN
FUNCTION_LN:
# t12 = X - 1.000000
    l.s $f1, f_LN_param_X
    l.s $f2, f_LN_const_1 
    sub.s $f0, $f1, $f2
    s.s $f0, t12
# t13 = X + 1.000000
    l.s $f1, f_LN_param_X
    l.s $f2, f_LN_const_2
    add.s $f0, $f1, $f2
    s.s $f0, t13
# U = t12 / t13
    l.s $f1, t12
    l.s $f2, t13
    div.s $f0,$f1,$f2
    s.s $f0, f_LN_var_U
# U2 = U * U
    l.s $f1, f_LN_var_U
    l.s $f2, f_LN_var_U
    mul.s $f0,$f1,$f2
    s.s $f0, f_LN_var_U2
# TERM = U
    l.s $f1, f_LN_var_U
    s.s $f1, f_LN_var_TERM
# SUMA = U
    l.s $f1, f_LN_var_U
    s.s $f1, f_LN_var_SUMA
# DIVISOR = 1.000000
    l.s $f1, f_LN_const_3
    s.s $f1, f_LN_var_DIVISOR
# L4:
    L4:
# t16 = DIVISOR < 59.000000
    l.s $f1, f_LN_var_DIVISOR
    l.s $f2, f_LN_const_4
    c.lt.s $f1, $f2
# ifFalse t16 goto L5 
    bc1f L5
# DIVISOR = DIVISOR + 2.000000
    l.s $f1, f_LN_var_DIVISOR
    l.s $f2, f_LN_const_5
    add.s $f0, $f1, $f2
    s.s $f0, f_LN_var_DIVISOR
# TERM = TERM * U2
    l.s $f1, f_LN_var_TERM
    l.s $f2, f_LN_var_U2
    mul.s $f0, $f1, $f2
    s.s $f0, f_LN_var_TERM
# t19 = TERM / DIVISOR
    l.s $f1, f_LN_var_TERM
    l.s $f2, f_LN_var_DIVISOR
    div.s $f0, $f1, $f2
    s.s $f0, t19

# SUMA = SUMA + t19
    l.s $f1, f_LN_var_SUMA
    l.s $f2, t19
    add.s $f0, $f1, $f2
    s.s $f0, f_LN_var_SUMA
# goto L4
    j L4
# L5:
    L5:
# return SUMA * 2.000000
    l.s $f1, f_LN_var_SUMA
    l.s $f2, f_LN_const_6
    mul.s $f0, $f1, $f2
# end_func LN
jr $ra

# begin_func EXPONENCIAL
FUNCTION_EXPONENCIAL:
# SUMA = 1.000000
    l.s $f1, f_EXPONENCIAL_const_1
    s.s $f1, f_EXPONENCIAL_var_SUMA
# TERM = 1.000000
    l.s $f1, f_EXPONENCIAL_const_2
    s.s $f1, f_EXPONENCIAL_var_TERM	
# K = 1
    lw $t1, f_EXPONENCIAL_const_3
    sw $t1, f_EXPONENCIAL_var_K	
# L6:
    L6:
# t22 = K <= 20
# ifFalse t22 goto L7
    lw $t1, f_EXPONENCIAL_var_K	
    lw $t2, f_EXPONENCIAL_const_4
    bge $t1, $t2, L7
# TERM = TERM * X
    l.s $f1, f_EXPONENCIAL_var_TERM
    l.s $f2, f_EXPONENCIAL_param_X
    mul.s $f0, $f1, $f2
    s.s $f0, f_EXPONENCIAL_var_TERM
# TERM = TERM / K 
    l.s $f1, f_EXPONENCIAL_var_TERM
    lw $t1, f_EXPONENCIAL_var_K
    mtc1 $t1, $f2
    cvt.s.w $f2, $f2
    div.s $f0, $f1, $f2
    s.s $f0, f_EXPONENCIAL_var_TERM
# SUMA = SUMA + TERM
    l.s $f1, f_EXPONENCIAL_var_SUMA
    l.s $f2, f_EXPONENCIAL_var_TERM
    add.s $f0, $f1, $f2
    s.s $f0, f_EXPONENCIAL_var_SUMA
# K = K + 1
    lw $t1, f_EXPONENCIAL_var_K
    lw $t2, f_EXPONENCIAL_const_5
    add $t0, $t1, $t2
    sw $t0, f_EXPONENCIAL_var_K
# goto L6
    j L6
# L7:
    L7:
# return SUMA
    l.s $f0, f_EXPONENCIAL_var_SUMA
# end_func EXPONENCIAL
jr $ra

# begin_func POTENCIA
FUNCTION_POTENCIA:
    addi $sp, $sp, -4
    sw $ra, 0($sp)
# param BASE
    l.s $f1, f_POTENCIA_param_BASE
    s.s $f1, f_LN_param_X
# call t27, LN
    jal FUNCTION_LN
    s.s $f0, t27
# t28 = EXP * t27
    l.s $f1, f_POTENCIA_param_EXP
    l.s $f2, t27
    mul.s $f0, $f1, $f2
# param t28
    s.s $f0, f_EXPONENCIAL_param_X
# call t29, EXPONENCIAL
    jal FUNCTION_EXPONENCIAL
# return t29
    s.s $f0, t29
    l.s $f0, t29
# end_func POTENCIA
    lw $ra, 0($sp)
    addi $sp, $sp, 4
jr $ra

# begin_func SENO
FUNCTION_SENO:
# TERM = X
    l.s $f1, f_SENO_param_X
    s.s $f1, f_SENO_var_TERM
# SUMA = X
    l.s $f1, f_SENO_param_X
    s.s $f1, f_SENO_var_SUMA
# X2 = X * X
    l.s $f1, f_SENO_param_X
    l.s $f2, f_SENO_param_X
    mul.s $f0, $f1, $f2
    s.s $f0, f_SENO_var_X2
# K = 2
    lw $t1, f_SENO_const_1
    sw $t1, f_SENO_var_K
# L8:
    L8:
# t31 = K <= 40
# ifFalse t31 goto L9
    lw $t1, f_SENO_var_K
    lw $t2, f_SENO_const_2
    bge $t1, $t2, L9
# t32 = - TERM
    l.s $f1, f_SENO_var_TERM
    neg.s $f2, $f1
    s.s $f2, t32
# TERM = t32 * X2
    l.s $f1, t32
    l.s $f2, f_SENO_var_X2
    mul.s $f0, $f1, $f2
    s.s $f0, f_SENO_var_TERM
# t34 = K + 1
    lw $t1, f_SENO_var_K
    lw $t2, f_SENO_const_3
    add $t0, $t1, $t2 
    sw $t0, t34
# t35 = K * t34
    lw $t1, f_SENO_var_K
    lw $t2, t34
    mul $t0, $t1, $t2
    sw $t0, t35
# TERM = TERM / t35
    l.s $f1, f_SENO_var_TERM
    lw $t2, t35
    mtc1 $t2, $f2
    cvt.s.w $f2, $f2
    div.s $f0, $f1, $f2
    s.s $f0, f_SENO_var_TERM
# SUMA = SUMA + TERM
    l.s $f1, f_SENO_var_SUMA
    l.s $f2, f_SENO_var_TERM
    add.s $f0, $f1, $f2
    s.s $f0, f_SENO_var_SUMA
# K = K + 2
    lw $t1, f_SENO_var_K
    lw $t2, f_SENO_const_4
    add $t0, $t1, $t2
    sw $t0, f_SENO_var_K
# goto L8
    j L8
# L9:
    L9:
# return SUMA
    l.s $f0, f_SENO_var_SUMA
# end_func SENO
jr  $ra

# begin_func COSENO
FUNCTION_COSENO:
# TERM = 1.000000
    l.s $f1, f_COSENO_const_1
    s.s $f1, f_COSENO_var_TERM
# SUMA = 1.000000 
    l.s $f1, f_COSENO_const_2
    s.s $f1, f_COSENO_var_SUMA
# X2 = X * X
    l.s $f1, f_COSENO_param_X
    l.s $f2, f_COSENO_param_X
    mul.s $f0, $f1, $f2
    s.s $f0, f_COSENO_var_X2
# K = 1
    lw $t1, f_COSENO_const_3
    sw $t1, f_COSENO_var_K
# L10:
    L10:
# t40 = K <= 39
# ifFalse t40 goto L11
    lw $t1, f_COSENO_var_K
    lw $t2, f_COSENO_const_4
    bgt $t1, $t2, L11
# t41 = - TERM
    l.s $f1, f_COSENO_var_TERM
    neg.s $f2, $f1
    s.s $f2, t41
# TERM = t41 * X2
    l.s $f1, t41
    l.s $f2, f_COSENO_var_X2
    mul.s $f0, $f1, $f2
    s.s $f0, f_COSENO_var_TERM
# t43 = K + 1
    lw $t1, f_COSENO_var_K
    lw $t2, f_COSENO_const_5
    add $t0, $t1, $t2
    sw $t0, t43
# t44 = K * t43
    lw $t1, f_COSENO_var_K
    lw $t2, t43
    mul $t0, $t1, $t2
    sw $t0, t44
# TERM = TERM / t44
    l.s $f1, f_COSENO_var_TERM
    lw $t1, t44
    mtc1 $t1, $f2
    cvt.s.w $f2, $f2
    div.s $f0, $f1, $f2
    s.s $f0, f_COSENO_var_TERM
# SUMA = SUMA + TERM
    l.s $f1, f_COSENO_var_SUMA
    l.s $f2, f_COSENO_var_TERM
    add.s $f0, $f1, $f2
    s.s $f0, f_COSENO_var_SUMA
# K = K + 2
    lw $t1, f_COSENO_var_K
    lw $t2, f_COSENO_const_6
    add $t0, $t1, $t2
    sw $t0, f_COSENO_var_K
# goto L10
    j L10
# L11:
    L11:
# return SUMA
    l.s $f0, f_COSENO_var_SUMA
# end_func COSENO
jr  $ra

# begin_func TANGENTE
FUNCTION_TANGENTE:
    addi $sp, $sp, -4 
    sw $ra, 0($sp)
# param X
    l.s $f1, f_TANGENTE_param_X
    s.s $f1, f_SENO_param_X
# call t48, SENO
    jal FUNCTION_SENO
    s.s $f0, t48
# param X
    l.s $f1, f_TANGENTE_param_X
    s.s $f1, f_COSENO_param_X
# call t49, COSENO
    jal FUNCTION_COSENO
    s.s $f0, t49
# return t48 / t49
    l.s $f1, t48
    l.s $f2, t49
    div.s $f0, $f1, $f2
# end_func TANGENTE
    lw $ra, 0($sp)
    addi $sp, $sp, 4
jr  $ra

# begin_func SECANTE
FUNCTION_SECANTE:
    addi $sp, $sp, -4 
    sw $ra, 0($sp)
# param X
    l.s $f1, f_SECANTE_param_X
    s.s $f1, f_COSENO_param_X
# call t51, COSENO
    jal FUNCTION_COSENO
    s.s $f0, t51
# return 1.000000 / t51
    l.s $f1, f_SECANTE_const_1
    l.s $f2, t51
    div.s $f0, $f1, $f2
# end_func SECANTE
    lw $ra, 0($sp)
    addi $sp, $sp, 4
jr  $ra

# begin_func COSECANTE
FUNCTION_COSECANTE:
    addi $sp, $sp, -4 
    sw $ra, 0($sp)
# param X
    l.s $f1, f_COSECANTE_param_X
    s.s $f1, f_SENO_param_X
# call t53, SENO
    jal FUNCTION_SENO
    s.s $f0, t53
# return 1.000000 / t53
    l.s $f1, f_COSECANTE_const_1
    l.s $f2, t53
    div.s $f0, $f1, $f2
# end_func COSECANTE
    lw $ra, 0($sp)
    addi $sp, $sp, 4
jr  $ra

# begin_func COTANGENTE
FUNCTION_COTANGENTE:
    addi $sp, $sp, -4 
    sw $ra, 0($sp)
# param X
    l.s $f1, f_COTANGENTE_param_X
    s.s $f1, f_COSENO_param_X
# call t55, COSENO
    jal FUNCTION_COSENO
    s.s $f0, t55
# param X
    l.s $f1, f_COTANGENTE_param_X
    s.s $f1, f_SENO_param_X
# call t56, SENO
    jal FUNCTION_SENO
    s.s $f0, t56
# return t55 / t56
    l.s $f1, t55
    l.s $f2, t56
    div.s $f0, $f1, $f2
# end_func COTANGENTE
    lw $ra, 0($sp)
    addi $sp, $sp, 4
jr  $ra

# begin_func MENU
FUNCTION_MENU:
# print "Seleccionar alguna de las opciones"
    li  $v0, 4
    la  $a0, f_MENU_const_1
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "1.-Calculadora basica"
    li  $v0, 4
    la  $a0, f_MENU_const_2
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "2.-Calculadora trigonometrica"
    li  $v0, 4
    la  $a0, f_MENU_const_3
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "3.-Salir"
    li  $v0, 4
    la  $a0, f_MENU_const_4
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# scan SELECT
    li  $v0, 5
    syscall
    sw  $v0, f_MENU_var_SELECT
    li  $v0, 11
    li  $a0, 10
    syscall
# return SELECT
    lw  $v0, f_MENU_var_SELECT
# end_func MENU
jr  $ra

FUNCTION_MENU_CALCULADORA_BASICA:
# begin_func MENU_CALCULADORA_BASICA
# print "1.-Suma"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_BASICA_const_1
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "2.-Resta"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_BASICA_const_2
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "3.-Multiplicacion"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_BASICA_const_3
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "4.-Division"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_BASICA_const_4
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "5.-Raiz"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_BASICA_const_5
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "6.-Potencia"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_BASICA_const_6
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "7.-Exponencial"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_BASICA_const_7
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "8.-Logaritmo natural"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_BASICA_const_8
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# scan SELECT
    li  $v0, 5
    syscall
    sw  $v0, f_MENU_CALCULADORA_BASICA_var_SELECT
    li  $v0, 11
    li  $a0, 10
    syscall
# return SELECT
    lw  $v0, f_MENU_CALCULADORA_BASICA_var_SELECT
# end_func MENU_CALCULADORA_BASICA
jr  $ra

# begin_func MENU_CALCULADORA_TRIGONOMETRICA
FUNCTION_MENU_CALCULADORA_TRIGONOMETRICA:
# print "1.-Seno"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_TRIGONOMETRICA_const_1
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "2.-Coseno"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_TRIGONOMETRICA_const_2
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "3.-Tangente"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_TRIGONOMETRICA_const_3
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "4.-Secante"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_TRIGONOMETRICA_const_4
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "5.-Cosecante"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_TRIGONOMETRICA_const_5
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# print "6.-Cotangente"
    li  $v0, 4
    la  $a0, f_MENU_CALCULADORA_TRIGONOMETRICA_const_6
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# scan SELECT
    li  $v0, 5
    syscall
    sw  $v0, f_MENU_CALCULADORA_TRIGONOMETRICA_var_SELECT
    li  $v0, 11
    li  $a0, 10
    syscall
# return SELECT
    lw  $v0, f_MENU_CALCULADORA_TRIGONOMETRICA_var_SELECT
# end_func MENU_CALCULADORA_TRIGONOMETRICA
jr $ra

# begin_func PROGRAMA
FUNCTION_PROGRAMA:
    addi $sp, $sp, -4 
    sw $ra, 0($sp)
# call SELECT, MENU
    jal FUNCTION_MENU
    sw $v0, f_PROGRAMA_var_SELECT
# t59 = SELECT == 3
# ifFalse t59 goto L13
    lw $t1, f_PROGRAMA_var_SELECT
    lw $t2, f_PROGRAMA_const_1
    bne $t1, $t2, L13
# ACTIVO = false
    lw $t1, false
    sw $t1, ACTIVO
# L13:
    L13:
# t60 = SELECT == 1
# ifFalse t60 goto L15
    lw $t1, f_PROGRAMA_var_SELECT
    lw $t2, f_PROGRAMA_const_2
    bne $t1, $t2, L15
# call OP, MENU_CALCULADORA_BASICA
    jal FUNCTION_MENU_CALCULADORA_BASICA
    sw $v0, f_PROGRAMA_var_OP
# t62 = OP == 1
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_3
    beq $t1, $t2, L18
# t63 = OP == 2
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_4
    beq $t1, $t2, L18
# t64 = OP == 3
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_5
    beq $t1, $t2, L18
# t65 = OP == 4
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_6
    beq $t1, $t2, L18
# t66 = OP == 6
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_7
    beq $t1, $t2, L18
# t67 = t65 || t66
# t68 = t64 || t67
# t69 = t63 || t68
# t70 = t62 || t69
# ifFalse t70 goto L17
    j L17
    L18:
# print "Ingrese valor 1:"
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_8
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# scan X
    li  $v0, 6
    syscall
    s.s  $f0, f_PROGRAMA_var_X
    li  $v0, 11
    li  $a0, 10
    syscall
# print "Ingrese valor 2:"
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_9
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# scan Y
    li  $v0, 6
    syscall
    s.s  $f0, f_PROGRAMA_var_Y
    li  $v0, 11
    li  $a0, 10
    syscall
# t71 = OP == 1
# ifFalse t71 goto L19
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_10
    bne $t1, $t2 L19
# t72 = "La suma de " + X
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_11
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
# t73 = t72 + " y "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_12
    syscall
# t74 = t73 + Y
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_Y
    mov.s $f12, $f0
    syscall
# t75 = t74 + " es "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_13
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_SUMA_param_X
# param Y
    l.s $f1, f_PROGRAMA_var_Y
    s.s $f1, f_SUMA_param_Y
# call t76, SUMA
    jal FUNCTION_SUMA
# t77 = t75 + t76
# print t77
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L17
    j L17
# L19:
    L19:
# t78 = OP == 2
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_14
    bne $t1, $t2 L20
# ifFalse t78 goto L20
# t79 = "La resta de " + X
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_15
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
# t80 = t79 + " y "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_16
    syscall
# t81 = t80 + Y
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_Y
    mov.s $f12, $f0
    syscall
# t82 = t81 + " es "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_17
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_RESTA_param_X
# param Y
    l.s $f1, f_PROGRAMA_var_Y
    s.s $f1, f_RESTA_param_Y
# call t83, RESTA
    jal FUNCTION_RESTA
# t84 = t82 + t83
# print t84
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L17
    j L17
# L20:
    L20:
# t85 = OP == 3
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_18
# ifFalse t85 goto L21
    bne $t1, $t2 L21
# t86 = "La multiplicacion de " + X
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_19
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
# t87 = t86 + " y "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_20
    syscall
# t88 = t87 + Y
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_Y
    mov.s $f12, $f0
    syscall
# t89 = t88 + " es "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_21
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_MULTIPLICACION_param_X
# param Y
    l.s $f1, f_PROGRAMA_var_Y
    s.s $f1, f_MULTIPLICACION_param_Y
# call t90, MULTIPLICACION
    jal FUNCTION_MULTIPLICACION
# t91 = t89 + t90
# print t91
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L17
    j L17
# L21:
    L21:
# t92 = OP == 4
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_22
# ifFalse t92 goto L22
    bne $t1, $t2 L22
# t93 = "La division de " + X
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_23
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
# t94 = t93 + " y "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_24
    syscall
# t95 = t94 + Y
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_Y
    mov.s $f12, $f0
    syscall
# t96 = t95 + " es "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_25
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_DIVISION_param_X
# param Y
    l.s $f1, f_PROGRAMA_var_Y
    s.s $f1, f_DIVISION_param_Y
# call t97, DIVISION
    jal FUNCTION_DIVISION
# t98 = t96 + t97
# print t98
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L17
    j L17
# L22:
    L22:
# t99 = OP == 6
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_26
# ifFalse t99 goto L17
    bne $t1, $t2, L17
# t100 = "La potencia de " + X
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_27
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
# t101 = t100 + "^"
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_28
    syscall
# t102 = t101 + Y
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_Y
    mov.s $f12, $f0
    syscall
# t103 = t102 + " es "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_29
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_POTENCIA_param_BASE
# param Y
    l.s $f1, f_PROGRAMA_var_Y
    s.s $f1, f_POTENCIA_param_EXP
# call t104, POTENCIA
    jal FUNCTION_POTENCIA
# t105 = t103 + t104
# print t105
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L17
    j L17
# L17:
    L17:
# t106 = OP == 5
# t107 = OP == 7
# t108 = OP == 8
# t110 = t106 || t107 || t108
# ifFalse t110 goto L15
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_30
    beq $t1, $t2, L17_INPUT
    lw $t2, f_PROGRAMA_const_34
    beq $t1, $t2, L17_INPUT
    lw $t2, f_PROGRAMA_const_37
    beq $t1, $t2, L17_INPUT
    j L15
    L17_INPUT:
# print "Ingrese el valor:"
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_31
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# scan X
    li  $v0, 6
    syscall
    s.s  $f0, f_PROGRAMA_var_X
    li  $v0, 11
    li  $a0, 10
    syscall
# t111 = OP == 5
# ifFalse t111 goto L27
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_30
    bne $t1, $t2, L27
# t112 = "La raiz cuadrada de " + X + " es "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_32
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_33
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_RAIZ_param_X
# call t114, RAIZ
    jal FUNCTION_RAIZ
# print t114
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L15
    j L15
# L27:
    L27:
# t116 = OP == 7
# ifFalse t116 goto L28
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_34
    bne $t1, $t2, L28
# t117 = "e^" + X + " = "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_35
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_36
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_EXPONENCIAL_param_X
# call t119, EXPONENCIAL
    jal FUNCTION_EXPONENCIAL
# print t119
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L15
    j L15
# L28:
    L28:
# t121 = OP == 8
# ifFalse t121 goto L15
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_37
    bne $t1, $t2, L15
# t122 = "ln(" + X + ") = "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_38
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_39
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_LN_param_X
# call t124, LN
    jal FUNCTION_LN
# print t124
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L15
    j L15
# L15:
   L15:
# t126 = SELECT == 2
# ifFalse t126 goto L31
    lw $t1, f_PROGRAMA_var_SELECT
    lw $t2, f_PROGRAMA_const_4
    bne $t1, $t2, L31
# call OP, MENU_CALCULADORA_TRIGONOMETRICA
    jal FUNCTION_MENU_CALCULADORA_TRIGONOMETRICA
    sw $v0, f_PROGRAMA_var_OP
# print "Ingrese el valor en radianes:"
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_40
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# scan X
    li  $v0, 6
    syscall
    s.s  $f0, f_PROGRAMA_var_X
    li  $v0, 11
    li  $a0, 10
    syscall
# t128 = OP == 1
# ifFalse t128 goto L33
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_3
    bne $t1, $t2, L33
# t129 = "sen(" + X + ") = "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_41
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_39
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_SENO_param_X
# call t131, SENO
    jal FUNCTION_SENO
# print t131
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L31
    j L31
# L33:
    L33:
# t133 = OP == 2
# ifFalse t133 goto L34
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_4
    bne $t1, $t2, L34
# t134 = "cos(" + X + ") = "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_42
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_39
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_COSENO_param_X
# call t136, COSENO
    jal FUNCTION_COSENO
# print t136
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L31
    j L31
# L34:
    L34:
# t138 = OP == 3
# ifFalse t138 goto L35
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_5
    bne $t1, $t2, L35
# t139 = "tan(" + X + ") = "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_43
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_39
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_TANGENTE_param_X
# call t141, TANGENTE
    jal FUNCTION_TANGENTE
# print t141
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L31
    j L31
# L35:
    L35:
# t143 = OP == 4
# ifFalse t143 goto L36
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_6
    bne $t1, $t2, L36
# t144 = "sec(" + X + ") = "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_44
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_39
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_SECANTE_param_X
# call t146, SECANTE
    jal FUNCTION_SECANTE
# print t146
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L31
    j L31
# L36:
    L36:
# t148 = OP == 5
# ifFalse t148 goto L37
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_30
    bne $t1, $t2, L37
# t149 = "csc(" + X + ") = "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_45
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_39
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_COSECANTE_param_X
# call t151, COSECANTE
    jal FUNCTION_COSECANTE
# print t151
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L31
    j L31
# L37:
    L37:
# t153 = OP == 6
# ifFalse t153 goto L31
    lw $t1, f_PROGRAMA_var_OP
    lw $t2, f_PROGRAMA_const_7
    bne $t1, $t2, L31
# t154 = "cot(" + X + ") = "
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_46
    syscall
    li $v0, 2
    l.s $f0, f_PROGRAMA_var_X
    mov.s $f12, $f0
    syscall
    li  $v0, 4
    la  $a0, f_PROGRAMA_const_39
    syscall
# param X
    l.s $f1, f_PROGRAMA_var_X
    s.s $f1, f_COTANGENTE_param_X
# call t156, COTANGENTE
    jal FUNCTION_COTANGENTE
# print t156
    li $v0, 2
    mov.s $f12, $f0
    syscall
    li  $v0, 11
    li  $a0, 10
    syscall
# goto L31
    j L31
# L31:
    L31:
# end_func PROGRAMA
    lw $ra, 0($sp)
    addi $sp, $sp, 4
jr $ra
