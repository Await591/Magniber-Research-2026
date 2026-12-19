== disasm RtlpInitRandomExVector ==
0x1801025a0: push    rbx
0x1801025a2: sub     rsp, 30h
0x1801025a6: and     [rsp+38h+var_18], 0
0x1801025ac: lea     r8, [rsp+38h+ProcessInformation]; ProcessInformation
0x1801025b1: mov     r9d, 4; ProcessInformationLength
0x1801025b7: or      rcx, 0FFFFFFFFFFFFFFFFh; ProcessHandle
0x1801025bb: lea     edx, [r9+20h]; ProcessInformationClass
0x1801025bf: call    NtQueryInformationProcess
0x1801025c4: test    eax, eax
0x1801025c6: jns     short loc_1801025D0
0x1801025c8: mov     ecx, eax
0x1801025ca: call    RtlRaiseStatus
0x1801025cf: align 10h
0x1801025d0: mov     r8d, [rsp+38h+ProcessInformation]
0x1801025d5: lea     r9, RtlpRandomExConstantVector
0x1801025dc: xor     r8d, cs:dword_180181388
0x1801025e3: mov     rbx, 200000005h
0x1801025ed: mov     r10d, 80h
0x1801025f3: mov     r11d, 7FFFFFC3h
0x1801025f9: mov     eax, r8d
0x1801025fc: imul    r8, rax, 7FFFFFEDh
0x180102603: mov     rax, rbx
0x180102606: add     r8, r11
0x180102609: mul     r8
0x18010260c: mov     rax, r8
0x18010260f: sub     rax, rdx
0x180102612: shr     rax, 1
0x180102615: add     rax, rdx
0x180102618: shr     rax, 1Eh
0x18010261c: imul    rcx, rax, 7FFFFFFFh
0x180102623: sub     r8, rcx
0x180102626: mov     [r9], r8d
0x180102629: lea     r9, [r9+4]
0x18010262d: sub     r10, 1
0x180102631: jnz     short loc_1801025F9
0x180102633: mov     ecx, r8d
0x180102636: mov     rax, rbx
0x180102639: imul    r8, rcx, 7FFFFFEDh
0x180102640: add     r8, r11
0x180102643: mul     r8
0x180102646: mov     rcx, r8
0x180102649: lea     eax, [r10+1]
0x18010264d: sub     rcx, rdx
0x180102650: shr     rcx, 1
0x180102653: add     rcx, rdx
0x180102656: shr     rcx, 1Eh
0x18010265a: imul    rcx, 7FFFFFFFh
0x180102661: sub     r8, rcx
0x180102664: mov     cs:RtlpRandomExAuxVarY, r8d
0x18010266b: add     rsp, 30h
0x18010266f: pop     rbx
0x180102670: retn
0x180102671: db 0CCh
0x180102672: align 20h
0x180102680: mov     [rsp+arg_0], rbx
0x180102685: xor     eax, eax
0x180102687: mov     r9d, ecx
0x18010268a: shl     r9, 2
0x18010268e: mov     r10d, eax
0x180102691: test    r9, r9
0x180102694: jz      short loc_1801026B9
0x180102696: mov     r11d, eax
0x180102699: lea     ecx, [r10+1]
0x18010269d: add     r10d, 2
0x1801026a1: movzx   r8d, word ptr [rdx+rcx*2]
0x1801026a6: movzx   ecx, word ptr [rdx+r11*2]
0x1801026ab: xor     r8, rcx
0x1801026ae: mov     r11d, r10d
0x1801026b1: add     rax, r8
0x1801026b4: cmp     r11, r9
0x1801026b7: jb      short loc_180102699
0x1801026b9: mov     rbx, [rsp+arg_0]
0x1801026be: retn
0x1801026bf: db 0CCh
0x1801026c0: db 10h dup(0CCh)
0x1801026d0: mov     rax, rsp
0x1801026d3: mov     [rax+8], rbx
0x1801026d7: mov     [rax+10h], rbp
0x1801026db: mov     [rax+18h], rsi
0x1801026df: mov     [rax+20h], rdi
0x1801026e3: push    r14
0x1801026e5: sub     rsp, 20h
0x1801026e9: mov     r14, rcx
0x1801026ec: mov     rbx, r9
0x1801026ef: add     rcx, 30h ; '0'
0x1801026f3: mov     rdi, r8
0x1801026f6: mov     esi, edx
0x1801026f8: call    RtlEnterCriticalSection
0x1801026fd: and     qword ptr [r14+28h], 0
0x180102702: mov     r9, rbx
== decompile ==
__int64 RtlpInitRandomExVector()
{
  NTSTATUS v0; // eax
  int *v1; // r9
  unsigned __int64 v2; // r8
  __int64 i; // r10
  int ProcessInformation; // [rsp+58h] [rbp+20h] BYREF

  v0 = NtQueryInformationProcess((HANDLE)0xFFFFFFFFFFFFFFFFLL, (PROCESSINFOCLASS)36, &ProcessInformation, 4u, nullptr);
  if ( v0 < 0 )
    RtlRaiseStatus((unsigned int)v0);
  v1 = RtlpRandomExConstantVector;
  LODWORD(v2) = dword_180181388 ^ ProcessInformation;
  for ( i = 128; i != 0; --i )
  {
    v2 = (2147483629 * (unsigned __int64)(unsigned int)v2 + 2147483587) % 0x7FFFFFFF;
    *v1++ = v2;
  }
  RtlpRandomExAuxVarY = (2147483629 * (unsigned __int64)(unsigned int)v2 + 2147483587) % 0x7FFFFFFF;
  return 1;
}

== xrefs to RtlpInitRandomExVector ==
0x18000a45e type=1
0x18002f82b type=3
0x18002f8fa type=3
0x180043cb0 type=1
0x1800a9e1e type=1
0x1800a9e2f type=1
0x1800b37e4 type=2
0x1800b37f8 type=1
0x1800b3809 type=1
0x1800b3875 type=2
0x1800b389a type=1
0x1800b38a6 type=3
0x1800b3958 type=2
0x1800b396c type=1
0x1800b397d type=1
0x1800b39eb type=2
0x1800b3a0e type=1
0x1800b3a1a type=3
== xrefs to vector/AuxVarY ==
0x18016a8e0 <- 0x18000a4d1 type=1 func=RtlpHeapGenerateRandomValue32
0x18016a8e0 <- 0x18002f8a4 type=2 func=RtlpHpLfhSubsegmentInitialize
0x18016a8e0 <- 0x18002f95d type=2 func=RtlpHpLfhSubsegmentInitialize
0x18016a8e0 <- 0x180043cc4 type=1 func=RtlRandomEx
0x18016a8e0 <- 0x1801025d5 type=1 func=RtlpInitRandomExVector
0x18016aae0 <- 0x18000a48a type=3 func=RtlpHeapGenerateRandomValue32
0x18016aae0 <- 0x18000a50a type=2 func=RtlpHeapGenerateRandomValue32
0x18016aae0 <- 0x18002f85d type=3 func=RtlpHpLfhSubsegmentInitialize
0x18016aae0 <- 0x18002f8df type=2 func=RtlpHpLfhSubsegmentInitialize
0x18016aae0 <- 0x18002f922 type=3 func=RtlpHpLfhSubsegmentInitialize
0x18016aae0 <- 0x18002f9a1 type=2 func=RtlpHpLfhSubsegmentInitialize
0x18016aae0 <- 0x180043ccb type=3 func=RtlRandomEx
0x18016aae0 <- 0x180043d46 type=2 func=RtlRandomEx
0x18016aae0 <- 0x180102664 type=2 func=RtlpInitRandomExVector
== callers of RtlRandomEx ==
0x1800e362b type=17 func=RtlpCreateIFEOKeyFilterKey
0x1800fe29b type=17 func=RtlpHeapTrkGenerateHashRandoms
0x18011f004 type=1 func=
0x180152188 type=1 func=
0x180174298 type=1 func=