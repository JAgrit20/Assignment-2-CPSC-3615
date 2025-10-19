# Q15: Absolute value
# int abs(int x) { return (x < 0) ? -x : x; }

.data
    prompt: .asciiz "Enter a number: "
    result_msg: .asciiz "Absolute value: "
    newline: .asciiz "\n"

.text
.globl main

main:
    # Print prompt
    li $v0, 4
    la $a0, prompt
    syscall

    # Read integer
    li $v0, 5
    syscall
    move $t0, $v0           # Save number in $t0

    # Call abs function
    move $a0, $t0           # Argument
    jal abs_func            # Call abs function

    move $t1, $v0           # Save result

    # Print result message
    li $v0, 4
    la $a0, result_msg
    syscall

    # Print result
    li $v0, 1
    move $a0, $t1
    syscall

    # Print newline
    li $v0, 4
    la $a0, newline
    syscall

    # Exit program
    li $v0, 10
    syscall

# Absolute value function
abs_func:
    # Argument: $a0 = x
    # Return value goes in $v0

    bgez $a0, return_positive   # if x >= 0, return x

    # x is negative, return -x
    sub $v0, $zero, $a0         # $v0 = 0 - x = -x
    jr $ra                      # return

return_positive:
    move $v0, $a0               # $v0 = x
    jr $ra                      # return
