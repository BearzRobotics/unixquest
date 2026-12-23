	.text
	.globl add
	.type add,@function
add:
	leal (%rdi,%rsi), %eax
	ret
