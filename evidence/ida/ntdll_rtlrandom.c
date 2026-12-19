===== RtlRandomEx @ 0x180043ca0 =====
// Alternative name is 'RtlRandom'
__int64 __fastcall RtlRandomEx(__int32 *a1)
{
  __int64 v2; // r8
  __int32 v3; // r9d
  __int32 v4; // r9d
  int v5; // ecx
  unsigned int v8; // r9d

  RtlRunOnceExecuteOnce(a1: &RtlpRandomExInit, a2: RtlpInitRandomExVector, a3: 0, a4: 0);
  v2 = RtlpRandomExAuxVarY & 0x7F;
  v3 = (2147483629 * (unsigned __int64)(unsigned int)*a1 + 2147483587) % 0x7FFFFFFF;
  *a1 = v3;
  v4 = _InterlockedExchange(&RtlpRandomExConstantVector[v2], v3);
  if ( MEMORY[0x7FFE0290] != 0 )
  {
    v5 = 0;
    while ( 1 )
    {
      __asm { rdrand  edx }
      if ( _CF != 0 )
        break;
      if ( (unsigned int)++v5 >= 0xA )
        goto LABEL_5;
    }
  }
  else
  {
LABEL_5:
    _EDX = 0;
  }
  v8 = _EDX ^ v4;
  _InterlockedExchangeAdd(&RtlpRandomExAuxVarY, v8);
  return v8;
}
----- disasm -----
0x180043ca0: push    rbx
0x180043ca2: sub     rsp, 20h
0x180043ca6: mov     rbx, rcx
0x180043ca9: lea     rdx, RtlpInitRandomExVector
0x180043cb0: lea     rcx, RtlpRandomExInit
0x180043cb7: xor     r9d, r9d
0x180043cba: xor     r8d, r8d
0x180043cbd: call    RtlRunOnceExecuteOnce
0x180043cc2: mov     eax, [rbx]
0x180043cc4: lea     rcx, RtlpRandomExConstantVector
0x180043ccb: mov     r8d, cs:RtlpRandomExAuxVarY
0x180043cd2: imul    r9, rax, 7FFFFFEDh
0x180043cd9: mov     rax, 200000005h
0x180043ce3: and     r8d, 7Fh
0x180043ce7: add     r9, 7FFFFFC3h
0x180043cee: mul     r9
0x180043cf1: mov     rax, r9
0x180043cf4: sub     rax, rdx
0x180043cf7: shr     rax, 1
0x180043cfa: add     rax, rdx
0x180043cfd: shr     rax, 1Eh
0x180043d01: imul    rax, 7FFFFFFFh
0x180043d08: sub     r9, rax
0x180043d0b: mov     [rbx], r9d
0x180043d0e: xchg    r9d, [rcx+r8*4]
0x180043d12: cmp     byte ptr ds:7FFE0290h, 0
0x180043d1a: jz      short loc_180043D3E
0x180043d1c: xor     ecx, ecx
0x180043d1e: lea     r8d, [rcx+1]
0x180043d22: rdrand  edx
0x180043d25: mov     eax, 0
0x180043d2a: mov     [rsp+28h+arg_0], edx
0x180043d2e: cmovb   eax, r8d
0x180043d32: test    eax, eax
0x180043d34: jnz     short loc_180043D40
0x180043d36: add     ecx, r8d
0x180043d39: cmp     ecx, 0Ah
0x180043d3c: jb      short loc_180043D22
0x180043d3e: xor     edx, edx
0x180043d40: xor     r9d, edx
0x180043d43: mov     ecx, r9d
0x180043d46: lock xadd cs:RtlpRandomExAuxVarY, ecx
0x180043d4e: mov     eax, r9d
0x180043d51: add     rsp, 20h
0x180043d55: pop     rbx
0x180043d56: retn
0x180043d57: db 0CCh
0x180043d58: align 20h
0x180043d60: mov     [rsp+arg_8], rbx
0x180043d65: mov     [rsp+arg_10], rbp
0x180043d6a: mov     [rsp+arg_18], rsi
0x180043d6f: push    rdi
0x180043d70: push    r12
0x180043d72: push    r13
0x180043d74: push    r14
0x180043d76: push    r15
0x180043d78: sub     rsp, 20h
0x180043d7c: mov     ebp, 7FFE0340h
0x180043d81: mov     r15, rcx
0x180043d84: xor     edi, edi
0x180043d86: mov     r13d, 7FFE0008h
0x180043d8c: lea     r12d, [rbp+10h]
0x180043d90: mov     rbx, [rbp+0]
0x180043d94: test    bl, 1
0x180043d97: jnz     short loc_180043E06
0x180043d99: mov     rsi, [r12]
0x180043d9d: lea     rcx, [rsp+48h+arg_0]
0x180043da2: mov     r14, [r13+0]
0x180043da6: call    RtlQueryPerformanceCounter
0x180043dab: mov     rax, [rbp+0]
0x180043daf: cmp     rax, rbx
0x180043db2: jnz     short loc_180043E06
0x180043db4: mov     rax, [rsp+48h+arg_0]
0x180043db9: mov     [r15], rax
0x180043dbc: cmp     rax, rsi
0x180043dbf: jbe     short loc_180043DE4
0x180043dc1: mov     cl, ds:7FFE0369h
0x180043dc8: sub     rax, rsi
0x180043dcb: lea     rdx, [rax-1]
0x180043dcf: test    cl, cl
0x180043dd1: jz      short loc_180043DD6
0x180043dd3: shl     rdx, cl
0x180043dd6: mov     rax, ds:7FFE0360h
0x180043dde: mul     rdx
0x180043de1: mov     rdi, rdx
0x180043de4: mov     rbx, [rsp+48h+arg_8]
0x180043de9: lea     rax, [r14+rdi]
0x180043ded: mov     rbp, [rsp+48h+arg_10]
0x180043df2: mov     rsi, [rsp+48h+arg_18]
0x180043df7: add     rsp, 20h
===== RtlRandom @ 0xffffffffffffffff =====
===== RtlUniform @ 0x180075b20 =====
ULONG __stdcall RtlUniform(PULONG Seed)
{
  unsigned __int64 v1; // r9

  v1 = (2147483629 * (unsigned __int64)*Seed + 2147483587) % 0x7FFFFFFF;
  *Seed = v1;
  return v1;
}
----- disasm -----
0x180075b20: mov     eax, [rcx]
0x180075b22: mov     r10, rcx
0x180075b25: imul    r9, rax, 7FFFFFEDh
0x180075b2c: mov     rax, 200000005h
0x180075b36: add     r9, 7FFFFFC3h
0x180075b3d: mul     r9
0x180075b40: mov     r8, r9
0x180075b43: sub     r8, rdx
0x180075b46: shr     r8, 1
0x180075b49: add     r8, rdx
0x180075b4c: shr     r8, 1Eh
0x180075b50: imul    rcx, r8, 7FFFFFFFh
0x180075b57: sub     r9, rcx
0x180075b5a: mov     [r10], r9d
0x180075b5d: mov     eax, r9d
0x180075b60: retn
0x180075b61: align 8
0x180075b68: mov     [rsp+arg_0], rbx
0x180075b6d: push    rdi
0x180075b6e: sub     rsp, 40h
0x180075b72: mov     dil, dl
0x180075b75: mov     rbx, rcx
0x180075b78: call    LdrControlFlowGuardEnforced
0x180075b7d: test    eax, eax
0x180075b7f: jz      short loc_180075BA5
0x180075b81: mov     rcx, qword ptr cs:xmmword_180181510+8
0x180075b88: cmp     rbx, rcx
0x180075b8b: jnb     short loc_180075BB1
0x180075b8d: lea     rdx, [rsp+48h+var_28]
0x180075b92: mov     rcx, rbx
0x180075b95: call    RtlpxLookupFunctionTable
0x180075b9a: cmp     qword ptr [rsp+48h+var_28+8], rbx
0x180075b9f: jnz     loc_1800C2414
0x180075ba5: mov     rbx, [rsp+48h+arg_0]
0x180075baa: add     rsp, 40h
0x180075bae: pop     rdi
0x180075baf: retn
0x180075bb0: db 0CCh
0x180075bb1: mov     eax, dword ptr cs:qword_180181520
0x180075bb7: add     rax, rcx
0x180075bba: cmp     rbx, rax
0x180075bbd: jnb     short loc_180075B8D
0x180075bbf: movaps  xmm0, cs:xmmword_180181510
0x180075bc6: movups  [rsp+48h+var_28], xmm0
0x180075bcb: jmp     short loc_180075B9A
0x180075bcd: align 20h
0x180075be0: sub     rsp, 28h
0x180075be4: cmp     rcx, 0FFFFFFFFFFFFFFFFh
0x180075be8: jnz     short loc_180075BF2
0x180075bea: mov     al, 1
0x180075bec: add     rsp, 28h
0x180075bf0: retn
0x180075bf1: align 2
0x180075bf2: mov     rdx, rcx
0x180075bf5: or      rcx, 0FFFFFFFFFFFFFFFFh
0x180075bf9: call    NtCompareObjects
0x180075bfe: test    eax, eax
0x180075c00: jns     short loc_180075BEA
0x180075c02: xor     al, al
0x180075c04: jmp     short loc_180075BEC
0x180075c06: align 10h
0x180075c10: push    rbx
0x180075c12: sub     rsp, 20h
0x180075c16: mov     rbx, rcx
0x180075c19: call    LdrpInitialize
0x180075c1e: mov     dl, 1
0x180075c20: mov     rcx, rbx
0x180075c23: call    ZwContinue
0x180075c28: mov     ecx, eax
0x180075c2a: call    RtlRaiseStatus
0x180075c2f: db 0CCh
0x180075c30: db 8 dup(0CCh)
0x180075c38: mov     [rsp+arg_0], rbx
0x180075c3d: push    rdi
0x180075c3e: sub     rsp, 20h
0x180075c42: cmp     cs:SecurityCookieInitialized, 0
0x180075c49: mov     rbx, rdx
0x180075c4c: mov     rdi, rcx
0x180075c4f: jz      short loc_180075C7F
0x180075c51: mov     rax, gs:30h
0x180075c5a: mov     ecx, 4000h
0x180075c5f: test    [rax+17EEh], cx
0x180075c66: jnz     short loc_180075C73
0x180075c68: mov     rdx, rbx
0x180075c6b: mov     rcx, rdi
0x180075c6e: call    _LdrpInitialize
0x180075c73: mov     rbx, [rsp+28h+arg_0]
0x180075c78: add     rsp, 20h
0x180075c7c: pop     rdi
0x180075c7d: retn