.text
.globl __chkstk
.p2align 4
__chkstk:
  leaq 8(%rsp), %r10
  movq %rax, %r11
  cmpq $4096, %r11
  jb 2f
1:
  subq $4096, %r10
  testb $0, (%r10)
  subq $4096, %r11
  cmpq $4096, %r11
  jae 1b
2:
  subq %r11, %r10
  testb $0, (%r10)
  retq

# Self-contained MSVC SSP ABI for freestanding /nodefaultlib DLLs.
# The linker seed is replaced per module by __security_init_cookie at
# DLL_PROCESS_ATTACH before any protected function runs. __security_check_cookie
# receives the saved cookie in RCX (Win64 fastcall) and fail-fasts via
# int 0x29 (FAST_FAIL_STACK_COOKIE_CHECK_FAILURE=2) on mismatch.
.data
.p2align 3
.globl __security_cookie
__security_cookie:
  .quad 0x2B992DDFA232

.text
.globl __security_check_cookie
.p2align 4
__security_check_cookie:
  movq __security_cookie(%rip), %rax
  cmpq %rax, %rcx
  je 1f
  movl $2, %ecx
  int $0x29
  int3
1:
  retq
