.data
    # --- Constantes del sistema ---
    __false: .word 0
    __true:  .word 1
    __nl:    .asciiz "\n"

    # --- Variables globales ---
    SELECT: .word 0
    X: .float 0.0
    Y: .float 0.0

    # --- Función COSENO ---
    f_COSENO_for_1_1_var_K: .word 0
    f_COSENO_loc_0_0_var_SUMA: .float 0.0
    f_COSENO_loc_0_0_var_TERM: .float 0.0
    f_COSENO_loc_0_0_var_X2: .float 0.0

    # --- Función EXPONENCIAL ---
    f_EXPONENCIAL_for_1_1_var_K: .float 0.0
    f_EXPONENCIAL_loc_0_0_var_SUMA: .float 0.0
    f_EXPONENCIAL_loc_0_0_var_TERM: .float 0.0

    # --- Función LN ---
    f_LN_loc_0_0_var_DIVISOR: .float 0.0
    f_LN_loc_0_0_var_SUMA: .float 0.0
    f_LN_loc_0_0_var_TERM: .float 0.0
    f_LN_loc_0_0_var_U: .float 0.0
    f_LN_loc_0_0_var_U2: .float 0.0

    # --- Función POTENCIA ---
    f_POTENCIA_loc_0_0_var_X2: .float 0.0
    f_POTENCIA_loc_0_0_var_X3: .float 0.0

    # --- Función RAIZ ---
    f_RAIZ_loc_0_0_var_DIFF: .float 0.0
    f_RAIZ_loc_0_0_var_GUESS: .float 0.0
    f_RAIZ_loc_0_0_var_NEWGUESS: .float 0.0

    # --- Función SENO ---
    f_SENO_for_1_1_var_K: .word 0
    f_SENO_loc_0_0_var_SUMA: .float 0.0
    f_SENO_loc_0_0_var_TERM: .float 0.0
    f_SENO_loc_0_0_var_X2: .float 0.0

    # --- Temporales ---
    t0: .float 0.0
    t1: .float 0.0
    t2: .float 0.0
    t3: .float 0.0
    t4: .float 0.0
    t5: .word 0
    t6: .float 0.0
    t7: .float 0.0
    t8: .float 0.0
    t9: .float 0.0
    t10: .word 0
    t11: .float 0.0
    t12: .float 0.0
    t13: .float 0.0
    t14: .float 0.0
    t15: .float 0.0
    t16: .word 0
    t17: .float 0.0
    t18: .float 0.0
    t19: .float 0.0
    t20: .float 0.0
    t21: .float 0.0
    t22: .word 0
    t23: .float 0.0
    t24: .float 0.0
    t25: .float 0.0
    t26: .float 0.0
    t27: .float 0.0
    t28: .float 0.0
    t29: .float 0.0
    t30: .float 0.0
    t31: .word 0
    t32: .float 0.0
    t33: .float 0.0
    t34: .word 0
    t35: .word 0
    t36: .float 0.0
    t37: .float 0.0
    t38: .word 0
    t39: .float 0.0
    t40: .word 0
    t41: .float 0.0
    t42: .float 0.0
    t43: .word 0
    t44: .word 0
    t45: .float 0.0
    t46: .float 0.0
    t47: .word 0
    t48: .float 0.0
    t49: .float 0.0
    t50: .float 0.0
    t51: .float 0.0
    t52: .float 0.0
    t53: .float 0.0
    t54: .float 0.0
    t55: .float 0.0
    t56: .float 0.0
    t57: .float 0.0
    t58: .word 0
    t59: .word 0
    t60: .word 0
    t61: .word 0
    t62: .word 0
    t63: .word 0
    t64: .word 0
    t65: .word 0
    t66: .word 0
    t67: .word 0
    t72: .float 0.0
    t74: .word 0
    t79: .float 0.0
    t81: .word 0
    t86: .float 0.0
    t88: .word 0
    t93: .float 0.0
    t95: .word 0
    t100: .float 0.0
    t102: .word 0
    t105: .float 0.0
    t107: .word 0
    t110: .float 0.0
    t112: .word 0
    t115: .float 0.0
    t117: .word 0
    t118: .word 0
    t119: .word 0
    t122: .float 0.0
    t124: .word 0
    t127: .float 0.0
    t129: .word 0
    t132: .float 0.0
    t134: .word 0
    t137: .float 0.0
    t139: .word 0
    t142: .float 0.0
    t144: .word 0
    t147: .float 0.0
    t149: .word 0
    t150: .word 0

    # --- Constantes flotantes ---
    __f0: .float 0.000000
    __f1: .float 2.000000
    __f2: .float 1.000000
    __f3: .float 0.000001
    __f4: .float 59.000000
    __f5: .float 20.000000

    # --- Literales de cadena ---
    __s0: .asciiz "Seleccionar alguna de las opciones"
    __s1: .asciiz "1.-Calculadora basica"
    __s2: .asciiz "2.-Calculadora trigonometrica"
    __s3: .asciiz "3.-Salir"
    __s4: .asciiz "1.-Suma"
    __s5: .asciiz "2.-Resta"
    __s6: .asciiz "3.-Multiplicacion"
    __s7: .asciiz "4.-Division"
    __s8: .asciiz "5.-Potencia"
    __s9: .asciiz "6.-Raiz"
    __s10: .asciiz "7.-Exponencial"
    __s11: .asciiz "8.-Logaritmo natural"
    __s12: .asciiz "1.-Seno"
    __s13: .asciiz "2.-Coseno"
    __s14: .asciiz "3.-Tangente"
    __s15: .asciiz "4.-Secante"
    __s16: .asciiz "5.-Cosecante"
    __s17: .asciiz "6.-Cotangente"
    __s18: .asciiz "Ingrese valor 1:"
    __s19: .asciiz "Ingrese valor 2:"
    __s20: .asciiz "Ingrese el valor:"
    __s21: .asciiz "Ingrese una opcion valida del menu"
    __s22: .asciiz "La suma de "
    __s23: .asciiz " y "
    __s24: .asciiz " es "
    __s25: .asciiz "La resta de "
    __s26: .asciiz "La multiplicacion de "
    __s27: .asciiz "La division de "
    __s28: .asciiz "La potencia de "
    __s29: .asciiz "^"
    __s30: .asciiz "La raiz cuadrada de "
    __s31: .asciiz "e^"
    __s32: .asciiz " = "
    __s33: .asciiz "ln("
    __s34: .asciiz ") = "
    __s35: .asciiz "Ingrese el valor en radianes:"
    __s36: .asciiz "sen("
    __s37: .asciiz "cos("
    __s38: .asciiz "tan("
    __s39: .asciiz "sec("
    __s40: .asciiz "csc("
    __s41: .asciiz "cot("
    __s42: .asciiz "Ingresa una opcion valida del menu"


.text
.globl main

main:
    l.s $f1, __f0
    s.s $f1, X
    l.s $f1, __f0
    s.s $f1, Y
    li $t0, 0
    sw $t0, SELECT
    # --- inicio del programa ---
    L38:
    jal FUNCTION_PROGRAMA
    sw $v0, t150
    li $t0, 1
    bnez $t0, L38
    # --- fin del programa ---
    li $v0, 10
    syscall

FUNCTION_SUMA:
    l.s $f1, X
    l.s $f2, Y
    add.s $f0, $f1, $f2
    s.s $f0, t0
    l.s $f0, t0
    j __exit_SUMA
    __exit_SUMA:
    jr $ra

FUNCTION_RESTA:
    l.s $f1, X
    l.s $f2, Y
    sub.s $f0, $f1, $f2
    s.s $f0, t1
    l.s $f0, t1
    j __exit_RESTA
    __exit_RESTA:
    jr $ra

FUNCTION_MULTIPLICACION:
    l.s $f1, X
    l.s $f2, Y
    mul.s $f0, $f1, $f2
    s.s $f0, t2
    l.s $f0, t2
    j __exit_MULTIPLICACION
    __exit_MULTIPLICACION:
    jr $ra

FUNCTION_DIVISION:
    l.s $f1, X
    l.s $f2, Y
    div.s $f0, $f1, $f2
    s.s $f0, t3
    l.s $f0, t3
    j __exit_DIVISION
    __exit_DIVISION:
    jr $ra

FUNCTION_RAIZ:
    l.s $f1, X
    l.s $f2, __f1
    div.s $f0, $f1, $f2
    s.s $f0, t4
    l.s $f1, t4
    s.s $f1, f_RAIZ_loc_0_0_var_GUESS
    l.s $f1, __f0
    s.s $f1, f_RAIZ_loc_0_0_var_NEWGUESS
    l.s $f1, __f2
    s.s $f1, f_RAIZ_loc_0_0_var_DIFF
    L0:
    l.s $f1, f_RAIZ_loc_0_0_var_DIFF
    l.s $f2, __f3
    c.lt.s $f2, $f1
    bc1t __ct1
    li $t0, 0
    j __ce1
    __ct1:
    li $t0, 1
    __ce1:
    sw $t0, t5
    lw $t0, t5
    beqz $t0, L1
    l.s $f1, X
    l.s $f2, f_RAIZ_loc_0_0_var_GUESS
    div.s $f0, $f1, $f2
    s.s $f0, t6
    l.s $f1, f_RAIZ_loc_0_0_var_GUESS
    l.s $f2, t6
    add.s $f0, $f1, $f2
    s.s $f0, t7
    l.s $f1, t7
    l.s $f2, __f1
    div.s $f0, $f1, $f2
    s.s $f0, t8
    l.s $f1, t8
    s.s $f1, f_RAIZ_loc_0_0_var_NEWGUESS
    l.s $f1, f_RAIZ_loc_0_0_var_NEWGUESS
    l.s $f2, f_RAIZ_loc_0_0_var_GUESS
    sub.s $f0, $f1, $f2
    s.s $f0, t9
    l.s $f1, t9
    s.s $f1, f_RAIZ_loc_0_0_var_DIFF
    l.s $f1, f_RAIZ_loc_0_0_var_DIFF
    l.s $f2, __f0
    c.lt.s $f1, $f2
    bc1t __ct2
    li $t0, 0
    j __ce2
    __ct2:
    li $t0, 1
    __ce2:
    sw $t0, t10
    lw $t0, t10
    beqz $t0, L2
    l.s $f1, f_RAIZ_loc_0_0_var_DIFF
    neg.s $f0, $f1
    s.s $f0, t11
    l.s $f1, t11
    s.s $f1, f_RAIZ_loc_0_0_var_DIFF
    j L3
    L2:
    L3:
    l.s $f1, f_RAIZ_loc_0_0_var_NEWGUESS
    s.s $f1, f_RAIZ_loc_0_0_var_GUESS
    j L0
    L1:
    l.s $f0, f_RAIZ_loc_0_0_var_GUESS
    j __exit_RAIZ
    __exit_RAIZ:
    jr $ra

FUNCTION_LN:
    l.s $f1, X
    l.s $f2, __f2
    sub.s $f0, $f1, $f2
    s.s $f0, t12
    l.s $f1, X
    l.s $f2, __f2
    add.s $f0, $f1, $f2
    s.s $f0, t13
    l.s $f1, t12
    l.s $f2, t13
    div.s $f0, $f1, $f2
    s.s $f0, t14
    l.s $f1, t14
    s.s $f1, f_LN_loc_0_0_var_U
    l.s $f1, f_LN_loc_0_0_var_U
    l.s $f2, f_LN_loc_0_0_var_U
    mul.s $f0, $f1, $f2
    s.s $f0, t15
    l.s $f1, t15
    s.s $f1, f_LN_loc_0_0_var_U2
    l.s $f1, f_LN_loc_0_0_var_U
    s.s $f1, f_LN_loc_0_0_var_TERM
    l.s $f1, f_LN_loc_0_0_var_U
    s.s $f1, f_LN_loc_0_0_var_SUMA
    l.s $f1, __f2
    s.s $f1, f_LN_loc_0_0_var_DIVISOR
    L4:
    l.s $f1, f_LN_loc_0_0_var_DIVISOR
    l.s $f2, __f4
    c.lt.s $f1, $f2
    bc1t __ct3
    li $t0, 0
    j __ce3
    __ct3:
    li $t0, 1
    __ce3:
    sw $t0, t16
    lw $t0, t16
    beqz $t0, L5
    l.s $f1, f_LN_loc_0_0_var_DIVISOR
    l.s $f2, __f1
    add.s $f0, $f1, $f2
    s.s $f0, t17
    l.s $f1, t17
    s.s $f1, f_LN_loc_0_0_var_DIVISOR
    l.s $f1, f_LN_loc_0_0_var_TERM
    l.s $f2, f_LN_loc_0_0_var_U2
    mul.s $f0, $f1, $f2
    s.s $f0, t18
    l.s $f1, t18
    s.s $f1, f_LN_loc_0_0_var_TERM
    l.s $f1, f_LN_loc_0_0_var_TERM
    l.s $f2, f_LN_loc_0_0_var_DIVISOR
    div.s $f0, $f1, $f2
    s.s $f0, t19
    l.s $f1, f_LN_loc_0_0_var_SUMA
    l.s $f2, t19
    add.s $f0, $f1, $f2
    s.s $f0, t20
    l.s $f1, t20
    s.s $f1, f_LN_loc_0_0_var_SUMA
    j L4
    L5:
    l.s $f1, f_LN_loc_0_0_var_SUMA
    l.s $f2, __f1
    mul.s $f0, $f1, $f2
    s.s $f0, t21
    l.s $f0, t21
    j __exit_LN
    __exit_LN:
    jr $ra

FUNCTION_EXPONENCIAL:
    l.s $f1, __f2
    s.s $f1, f_EXPONENCIAL_loc_0_0_var_SUMA
    l.s $f1, __f2
    s.s $f1, f_EXPONENCIAL_loc_0_0_var_TERM
    l.s $f1, __f2
    s.s $f1, f_EXPONENCIAL_for_1_1_var_K
    L6:
    l.s $f1, f_EXPONENCIAL_for_1_1_var_K
    l.s $f2, __f5
    c.le.s $f1, $f2
    bc1t __ct4
    li $t0, 0
    j __ce4
    __ct4:
    li $t0, 1
    __ce4:
    sw $t0, t22
    lw $t0, t22
    beqz $t0, L7
    l.s $f1, f_EXPONENCIAL_loc_0_0_var_TERM
    l.s $f2, X
    mul.s $f0, $f1, $f2
    s.s $f0, t23
    l.s $f1, t23
    s.s $f1, f_EXPONENCIAL_loc_0_0_var_TERM
    l.s $f1, f_EXPONENCIAL_loc_0_0_var_TERM
    l.s $f2, f_EXPONENCIAL_for_1_1_var_K
    div.s $f0, $f1, $f2
    s.s $f0, t24
    l.s $f1, t24
    s.s $f1, f_EXPONENCIAL_loc_0_0_var_TERM
    l.s $f1, f_EXPONENCIAL_loc_0_0_var_SUMA
    l.s $f2, f_EXPONENCIAL_loc_0_0_var_TERM
    add.s $f0, $f1, $f2
    s.s $f0, t25
    l.s $f1, t25
    s.s $f1, f_EXPONENCIAL_loc_0_0_var_SUMA
    l.s $f1, f_EXPONENCIAL_for_1_1_var_K
    l.s $f2, __f2
    add.s $f0, $f1, $f2
    s.s $f0, t26
    l.s $f1, t26
    s.s $f1, f_EXPONENCIAL_for_1_1_var_K
    j L6
    L7:
    l.s $f0, f_EXPONENCIAL_loc_0_0_var_SUMA
    j __exit_EXPONENCIAL
    __exit_EXPONENCIAL:
    jr $ra

FUNCTION_POTENCIA:
    addi $sp, $sp, -4
    sw $ra, 0($sp)
    l.s $f1, X
    s.s $f1, f_POTENCIA_loc_0_0_var_X2
    jal FUNCTION_LN
    s.s $f0, t27
    l.s $f1, Y
    l.s $f2, t27
    mul.s $f0, $f1, $f2
    s.s $f0, t28
    l.s $f1, t28
    s.s $f1, X
    jal FUNCTION_EXPONENCIAL
    s.s $f0, t29
    l.s $f1, t29
    s.s $f1, f_POTENCIA_loc_0_0_var_X3
    l.s $f1, f_POTENCIA_loc_0_0_var_X2
    s.s $f1, X
    l.s $f0, f_POTENCIA_loc_0_0_var_X3
    j __exit_POTENCIA
    __exit_POTENCIA:
    lw $ra, 0($sp)
    addi $sp, $sp, 4
    jr $ra

FUNCTION_SENO:
    l.s $f1, X
    s.s $f1, f_SENO_loc_0_0_var_TERM
    l.s $f1, X
    s.s $f1, f_SENO_loc_0_0_var_SUMA
    l.s $f1, X
    l.s $f2, X
    mul.s $f0, $f1, $f2
    s.s $f0, t30
    l.s $f1, t30
    s.s $f1, f_SENO_loc_0_0_var_X2
    li $t0, 2
    sw $t0, f_SENO_for_1_1_var_K
    L8:
    lw $t1, f_SENO_for_1_1_var_K
    li $t2, 40
    sle $t0, $t1, $t2
    sw $t0, t31
    lw $t0, t31
    beqz $t0, L9
    l.s $f1, f_SENO_loc_0_0_var_TERM
    neg.s $f0, $f1
    s.s $f0, t32
    l.s $f1, t32
    l.s $f2, f_SENO_loc_0_0_var_X2
    mul.s $f0, $f1, $f2
    s.s $f0, t33
    l.s $f1, t33
    s.s $f1, f_SENO_loc_0_0_var_TERM
    lw $t1, f_SENO_for_1_1_var_K
    li $t2, 1
    add $t0, $t1, $t2
    sw $t0, t34
    lw $t1, f_SENO_for_1_1_var_K
    lw $t2, t34
    mul $t0, $t1, $t2
    sw $t0, t35
    l.s $f1, f_SENO_loc_0_0_var_TERM
    lw $t1, t35
    mtc1 $t1, $f2
    cvt.s.w $f2, $f2
    div.s $f0, $f1, $f2
    s.s $f0, t36
    l.s $f1, t36
    s.s $f1, f_SENO_loc_0_0_var_TERM
    l.s $f1, f_SENO_loc_0_0_var_SUMA
    l.s $f2, f_SENO_loc_0_0_var_TERM
    add.s $f0, $f1, $f2
    s.s $f0, t37
    l.s $f1, t37
    s.s $f1, f_SENO_loc_0_0_var_SUMA
    lw $t1, f_SENO_for_1_1_var_K
    li $t2, 2
    add $t0, $t1, $t2
    sw $t0, t38
    lw $t0, t38
    sw $t0, f_SENO_for_1_1_var_K
    j L8
    L9:
    l.s $f0, f_SENO_loc_0_0_var_SUMA
    j __exit_SENO
    __exit_SENO:
    jr $ra

FUNCTION_COSENO:
    l.s $f1, __f2
    s.s $f1, f_COSENO_loc_0_0_var_TERM
    l.s $f1, __f2
    s.s $f1, f_COSENO_loc_0_0_var_SUMA
    l.s $f1, X
    l.s $f2, X
    mul.s $f0, $f1, $f2
    s.s $f0, t39
    l.s $f1, t39
    s.s $f1, f_COSENO_loc_0_0_var_X2
    li $t0, 1
    sw $t0, f_COSENO_for_1_1_var_K
    L10:
    lw $t1, f_COSENO_for_1_1_var_K
    li $t2, 39
    sle $t0, $t1, $t2
    sw $t0, t40
    lw $t0, t40
    beqz $t0, L11
    l.s $f1, f_COSENO_loc_0_0_var_TERM
    neg.s $f0, $f1
    s.s $f0, t41
    l.s $f1, t41
    l.s $f2, f_COSENO_loc_0_0_var_X2
    mul.s $f0, $f1, $f2
    s.s $f0, t42
    l.s $f1, t42
    s.s $f1, f_COSENO_loc_0_0_var_TERM
    lw $t1, f_COSENO_for_1_1_var_K
    li $t2, 1
    add $t0, $t1, $t2
    sw $t0, t43
    lw $t1, f_COSENO_for_1_1_var_K
    lw $t2, t43
    mul $t0, $t1, $t2
    sw $t0, t44
    l.s $f1, f_COSENO_loc_0_0_var_TERM
    lw $t1, t44
    mtc1 $t1, $f2
    cvt.s.w $f2, $f2
    div.s $f0, $f1, $f2
    s.s $f0, t45
    l.s $f1, t45
    s.s $f1, f_COSENO_loc_0_0_var_TERM
    l.s $f1, f_COSENO_loc_0_0_var_SUMA
    l.s $f2, f_COSENO_loc_0_0_var_TERM
    add.s $f0, $f1, $f2
    s.s $f0, t46
    l.s $f1, t46
    s.s $f1, f_COSENO_loc_0_0_var_SUMA
    lw $t1, f_COSENO_for_1_1_var_K
    li $t2, 2
    add $t0, $t1, $t2
    sw $t0, t47
    lw $t0, t47
    sw $t0, f_COSENO_for_1_1_var_K
    j L10
    L11:
    l.s $f0, f_COSENO_loc_0_0_var_SUMA
    j __exit_COSENO
    __exit_COSENO:
    jr $ra

FUNCTION_TANGENTE:
    addi $sp, $sp, -4
    sw $ra, 0($sp)
    jal FUNCTION_SENO
    s.s $f0, t48
    jal FUNCTION_COSENO
    s.s $f0, t49
    l.s $f1, t48
    l.s $f2, t49
    div.s $f0, $f1, $f2
    s.s $f0, t50
    l.s $f0, t50
    j __exit_TANGENTE
    __exit_TANGENTE:
    lw $ra, 0($sp)
    addi $sp, $sp, 4
    jr $ra

FUNCTION_SECANTE:
    addi $sp, $sp, -4
    sw $ra, 0($sp)
    jal FUNCTION_COSENO
    s.s $f0, t51
    l.s $f1, __f2
    l.s $f2, t51
    div.s $f0, $f1, $f2
    s.s $f0, t52
    l.s $f0, t52
    j __exit_SECANTE
    __exit_SECANTE:
    lw $ra, 0($sp)
    addi $sp, $sp, 4
    jr $ra

FUNCTION_COSECANTE:
    addi $sp, $sp, -4
    sw $ra, 0($sp)
    jal FUNCTION_SENO
    s.s $f0, t53
    l.s $f1, __f2
    l.s $f2, t53
    div.s $f0, $f1, $f2
    s.s $f0, t54
    l.s $f0, t54
    j __exit_COSECANTE
    __exit_COSECANTE:
    lw $ra, 0($sp)
    addi $sp, $sp, 4
    jr $ra

FUNCTION_COTANGENTE:
    addi $sp, $sp, -4
    sw $ra, 0($sp)
    jal FUNCTION_COSENO
    s.s $f0, t55
    jal FUNCTION_SENO
    s.s $f0, t56
    l.s $f1, t55
    l.s $f2, t56
    div.s $f0, $f1, $f2
    s.s $f0, t57
    l.s $f0, t57
    j __exit_COTANGENTE
    __exit_COTANGENTE:
    lw $ra, 0($sp)
    addi $sp, $sp, 4
    jr $ra

FUNCTION_MENU:
    li $v0, 4
    la $a0, __s0
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s1
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s3
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 5
    syscall
    sw $v0, SELECT
    __exit_MENU:
    jr $ra

FUNCTION_MENU_CALCULADORA_BASICA:
    li $v0, 4
    la $a0, __s4
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s5
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s6
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s7
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s8
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s9
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s10
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s11
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 5
    syscall
    sw $v0, SELECT
    __exit_MENU_CALCULADORA_BASICA:
    jr $ra

FUNCTION_MENU_CALCULADORA_TRIGONOMETRICA:
    li $v0, 4
    la $a0, __s12
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s13
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s14
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s15
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s16
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 4
    la $a0, __s17
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 5
    syscall
    sw $v0, SELECT
    __exit_MENU_CALCULADORA_TRIGONOMETRICA:
    jr $ra

FUNCTION_PROGRAMA:
    addi $sp, $sp, -4
    sw $ra, 0($sp)
    jal FUNCTION_MENU
    sw $v0, t58
    lw $t1, SELECT
    li $t2, 1
    seq $t0, $t1, $t2
    sw $t0, t59
    lw $t0, t59
    beqz $t0, L12
    jal FUNCTION_MENU_CALCULADORA_BASICA
    sw $v0, t60
    lw $t1, SELECT
    li $t2, 0
    sgt $t0, $t1, $t2
    sw $t0, t61
    lw $t1, SELECT
    li $t2, 6
    slt $t0, $t1, $t2
    sw $t0, t62
    lw $t1, t61
    lw $t2, t62
    and $t0, $t1, $t2
    sw $t0, t63
    lw $t0, t63
    beqz $t0, L14
    li $v0, 4
    la $a0, __s18
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 6
    syscall
    s.s $f0, X
    li $v0, 4
    la $a0, __s19
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    li $v0, 6
    syscall
    s.s $f0, Y
    j L15
    L14:
    lw $t1, SELECT
    li $t2, 5
    sgt $t0, $t1, $t2
    sw $t0, t64
    lw $t1, SELECT
    li $t2, 9
    slt $t0, $t1, $t2
    sw $t0, t65
    lw $t1, t64
    lw $t2, t65
    and $t0, $t1, $t2
    sw $t0, t66
    lw $t0, t66
    beqz $t0, L16
    li $v0, 4
    la $a0, __s20
    syscall
    li $v0, 6
    syscall
    s.s $f0, X
    j L17
    L16:
    li $v0, 4
    la $a0, __s21
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j __exit_PROGRAMA
    L17:
    L15:
    lw $t1, SELECT
    li $t2, 1
    seq $t0, $t1, $t2
    sw $t0, t67
    lw $t0, t67
    beqz $t0, L19
    jal FUNCTION_SUMA
    s.s $f0, t72
    li $v0, 4
    la $a0, __s22
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s23
    syscall
    l.s $f12, Y
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s24
    syscall
    l.s $f12, t72
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L18
    L19:
    lw $t1, SELECT
    li $t2, 2
    seq $t0, $t1, $t2
    sw $t0, t74
    lw $t0, t74
    beqz $t0, L20
    jal FUNCTION_RESTA
    s.s $f0, t79
    li $v0, 4
    la $a0, __s25
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s23
    syscall
    l.s $f12, Y
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s24
    syscall
    l.s $f12, t79
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L18
    L20:
    lw $t1, SELECT
    li $t2, 3
    seq $t0, $t1, $t2
    sw $t0, t81
    lw $t0, t81
    beqz $t0, L21
    jal FUNCTION_MULTIPLICACION
    s.s $f0, t86
    li $v0, 4
    la $a0, __s26
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s23
    syscall
    l.s $f12, Y
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s24
    syscall
    l.s $f12, t86
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L18
    L21:
    lw $t1, SELECT
    li $t2, 4
    seq $t0, $t1, $t2
    sw $t0, t88
    lw $t0, t88
    beqz $t0, L22
    jal FUNCTION_DIVISION
    s.s $f0, t93
    li $v0, 4
    la $a0, __s27
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s23
    syscall
    l.s $f12, Y
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s24
    syscall
    l.s $f12, t93
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L18
    L22:
    lw $t1, SELECT
    li $t2, 5
    seq $t0, $t1, $t2
    sw $t0, t95
    lw $t0, t95
    beqz $t0, L23
    jal FUNCTION_POTENCIA
    s.s $f0, t100
    li $v0, 4
    la $a0, __s28
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s29
    syscall
    l.s $f12, Y
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s24
    syscall
    l.s $f12, t100
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L18
    L23:
    lw $t1, SELECT
    li $t2, 6
    seq $t0, $t1, $t2
    sw $t0, t102
    lw $t0, t102
    beqz $t0, L24
    jal FUNCTION_RAIZ
    s.s $f0, t105
    li $v0, 4
    la $a0, __s30
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s24
    syscall
    l.s $f12, t105
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L18
    L24:
    lw $t1, SELECT
    li $t2, 7
    seq $t0, $t1, $t2
    sw $t0, t107
    lw $t0, t107
    beqz $t0, L25
    jal FUNCTION_EXPONENCIAL
    s.s $f0, t110
    li $v0, 4
    la $a0, __s31
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s32
    syscall
    l.s $f12, t110
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L18
    L25:
    lw $t1, SELECT
    li $t2, 8
    seq $t0, $t1, $t2
    sw $t0, t112
    lw $t0, t112
    beqz $t0, L26
    jal FUNCTION_LN
    s.s $f0, t115
    li $v0, 4
    la $a0, __s33
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s34
    syscall
    l.s $f12, t115
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L18
    L26:
    L18:
    j L13
    L12:
    lw $t1, SELECT
    li $t2, 2
    seq $t0, $t1, $t2
    sw $t0, t117
    lw $t0, t117
    beqz $t0, L27
    jal FUNCTION_MENU_CALCULADORA_TRIGONOMETRICA
    sw $v0, t118
    li $v0, 4
    la $a0, __s35
    syscall
    li $v0, 6
    syscall
    s.s $f0, X
    lw $t1, SELECT
    li $t2, 1
    seq $t0, $t1, $t2
    sw $t0, t119
    lw $t0, t119
    beqz $t0, L30
    jal FUNCTION_SENO
    s.s $f0, t122
    li $v0, 4
    la $a0, __s36
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s34
    syscall
    l.s $f12, t122
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L29
    L30:
    lw $t1, SELECT
    li $t2, 2
    seq $t0, $t1, $t2
    sw $t0, t124
    lw $t0, t124
    beqz $t0, L31
    jal FUNCTION_COSENO
    s.s $f0, t127
    li $v0, 4
    la $a0, __s37
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s34
    syscall
    l.s $f12, t127
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L29
    L31:
    lw $t1, SELECT
    li $t2, 3
    seq $t0, $t1, $t2
    sw $t0, t129
    lw $t0, t129
    beqz $t0, L32
    jal FUNCTION_TANGENTE
    s.s $f0, t132
    li $v0, 4
    la $a0, __s38
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s34
    syscall
    l.s $f12, t132
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L29
    L32:
    lw $t1, SELECT
    li $t2, 4
    seq $t0, $t1, $t2
    sw $t0, t134
    lw $t0, t134
    beqz $t0, L33
    jal FUNCTION_SECANTE
    s.s $f0, t137
    li $v0, 4
    la $a0, __s39
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s34
    syscall
    l.s $f12, t137
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L29
    L33:
    lw $t1, SELECT
    li $t2, 5
    seq $t0, $t1, $t2
    sw $t0, t139
    lw $t0, t139
    beqz $t0, L34
    jal FUNCTION_COSECANTE
    s.s $f0, t142
    li $v0, 4
    la $a0, __s40
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s34
    syscall
    l.s $f12, t142
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L29
    L34:
    lw $t1, SELECT
    li $t2, 6
    seq $t0, $t1, $t2
    sw $t0, t144
    lw $t0, t144
    beqz $t0, L35
    jal FUNCTION_COTANGENTE
    s.s $f0, t147
    li $v0, 4
    la $a0, __s41
    syscall
    l.s $f12, X
    li $v0, 2
    syscall
    li $v0, 4
    la $a0, __s34
    syscall
    l.s $f12, t147
    li $v0, 2
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    j L29
    L35:
    L29:
    j L28
    L27:
    lw $t1, SELECT
    li $t2, 3
    seq $t0, $t1, $t2
    sw $t0, t149
    lw $t0, t149
    beqz $t0, L36
    li $v0, 10
    syscall
    j L37
    L36:
    li $v0, 4
    la $a0, __s42
    syscall
    li $v0, 11
    li $a0, 10
    syscall
    L37:
    L28:
    L13:
    __exit_PROGRAMA:
    lw $ra, 0($sp)
    addi $sp, $sp, 4
    jr $ra

