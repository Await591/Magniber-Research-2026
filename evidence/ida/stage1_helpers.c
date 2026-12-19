===== sub_00C68 =====
char __fastcall sub_10000C68(__int64 a1, __int64 a2, unsigned int a3, __int64 a4, char *a5)
{
  char *v7; // r9
  unsigned int v8; // eax
  char v9; // cl
  char *i; // rdx
  char v11; // cl

  v7 = a5;
  do
  {
    v8 = 10 * (a3 / 0xA);
    v9 = *(_BYTE *)(a3 % 0xA + a4);
    a3 /= 0xAu;
    *v7++ = v9;
  }
  while ( a3 != 0 );
  *v7 = 0;
  for ( i = v7 - 1; i > a5; --i )
  {
    LOBYTE(v8) = *a5;
    v11 = *i;
    *i = *a5;
    *a5++ = v11;
  }
  return v8;
}

===== sub_00CB8 =====
unsigned __int16 *__fastcall sub_10000CB8(__int64 a1, __int64 a2, __int64 a3, unsigned __int16 *a4)
{
  unsigned __int16 v4; // ax
  unsigned __int16 *v6; // r8
  __int64 v7; // r9
  _WORD *i; // rdx

  v4 = *a4;
  v6 = a4;
  if ( *a4 != 0 )
  {
    v7 = -a3;
    while ( 2 )
    {
      for ( i = (_WORD *)a3; v4 != 0; v4 = *(unsigned __int16 *)((char *)v6 + (_QWORD)i + v7) )
      {
        if ( *i == 0 )
          return v6;
        if ( v4 != *i && v4 != (unsigned __int16)*i - 32 )
          break;
        ++i;
      }
      if ( *i == 0 )
        return v6;
      v4 = *++v6;
      if ( *v6 != 0 )
        continue;
      break;
    }
  }
  return nullptr;
}

===== sub_00D18 =====
__int64 __fastcall sub_10000D18(__int64 a1, __int64 a2, unsigned __int16 *a3, unsigned __int16 *a4)
{
  unsigned int v5; // r8d
  __int16 *v6; // r9
  __int16 v7; // ax
  __int16 *v8; // rcx
  __int16 v9; // ax
  int v10; // ecx
  int v11; // eax
  signed __int64 v12; // r10

  v5 = 0;
  v6 = (__int16 *)a4;
  do
    v7 = *v6++;
  while ( v7 != 0 );
  if ( ((char *)v6 - (char *)a4) >> 1 != 1 )
  {
    v8 = (__int16 *)a3;
    do
      v9 = *v8++;
    while ( v9 != 0 );
    if ( ((char *)v8 - (char *)a3) >> 1 != 1 )
    {
      v10 = *a3;
      v11 = *a4 - v10;
      if ( v11 == 0 )
      {
        v12 = (char *)a4 - (char *)a3;
        do
        {
          if ( (_WORD)v10 == 0 )
            break;
          v10 = *++a3;
          v11 = *(unsigned __int16 *)((char *)a3 + v12) - v10;
        }
        while ( v11 == 0 );
      }
      if ( v11 >= 0 )
      {
        if ( v11 <= 0 )
          JUMPOUT(0x20000D8A);
        return 1;
      }
      else
      {
        return (unsigned int)-1;
      }
    }
  }
  return v5;
}

===== sub_00D94 =====
__int64 __fastcall sub_10000D94(__int64 a1, __int64 a2, __int16 *a3, __int64 a4)
{
  __int16 *v5; // r8
  __int16 v6; // ax
  __int64 v7; // rcx
  __int16 v8; // ax

  v5 = a3;
  do
    v6 = *v5++;
  while ( v6 != 0 );
  if ( v5 - a3 != 1 )
  {
    v7 = a4 - (_QWORD)a3;
    do
    {
      v8 = *a3;
      *(__int16 *)((char *)a3 + v7) = *a3;
      ++a3;
    }
    while ( v8 != 0 );
  }
  return a4;
}

===== sub_00DCC =====
__int16 *__fastcall sub_10000DCC(__int64 a1, __int64 a2, __int16 *a3, __int16 *a4)
{
  __int16 *v4; // r10
  char *v5; // r9
  __int16 *v6; // r8
  __int16 v7; // ax
  __int16 v8; // ax
  signed __int64 v9; // r9
  __int16 v10; // ax

  v4 = a4;
  v5 = (char *)a4;
  v6 = a3;
  do
    v7 = *v6++;
  while ( v7 != 0 );
  if ( v6 - a3 != 1 )
  {
    do
      v8 = *a4++;
    while ( v8 != 0 );
    if ( a4 - v4 != 1 )
    {
      if ( *v4 != 0 )
      {
        do
          v5 += 2;
        while ( *(_WORD *)v5 != 0 );
      }
      v9 = v5 - (char *)a3;
      do
      {
        v10 = *a3;
        *(__int16 *)((char *)a3 + v9) = *a3;
        ++a3;
      }
      while ( v10 != 0 );
    }
  }
  return v4;
}

===== sub_00E30 =====
char *__fastcall sub_10000E30(__int64 a1, __int64 a2, char *a3, char *a4)
{
  char *v4; // r10
  char *v5; // r9
  char *v6; // r8
  char v7; // al
  char v8; // al
  __int64 v9; // r9
  char v10; // al

  v4 = a4;
  v5 = a4;
  v6 = a3;
  do
    v7 = *v6++;
  while ( v7 != 0 );
  if ( v6 - a3 != 1 )
  {
    do
      v8 = *a4++;
    while ( v8 != 0 );
    if ( a4 - v4 != 1 )
    {
      if ( *v4 != 0 )
      {
        do
          ++v5;
        while ( *v5 != 0 );
      }
      v9 = v5 - a3;
      do
      {
        v10 = *a3;
        a3[v9] = *a3;
        ++a3;
      }
      while ( v10 != 0 );
    }
  }
  return v4;
}

===== sub_00E80 =====
_BYTE *__fastcall sub_10000E80(
        __int64 a1,
        __int64 a2,
        char a3,
        char a4,
        _DWORD a5,
        _DWORD a6,
        __int64 a7,
        __int64 a8,
        _BYTE *a9,
        __int64 a10)
{
  char v11; // di
  _BYTE *v12; // rcx
  unsigned int v13; // edx
  _BYTE *v14; // r8
  _DWORD v16[2]; // [rsp+30h] [rbp-10h] BYREF
  __int16 v17; // [rsp+38h] [rbp-8h]
  char v18; // [rsp+3Ah] [rbp-6h]

  a9 = nullptr;
  LOBYTE(a1) = a4;
  a10 = 11;
  v16[0] = -1194226868;
  v16[1] = 0;
  v17 = 1295;
  v18 = -61;
  if ( MEMORY[0x7FFE026C] == 10 )
    sub_10003A86(a1, a2, a3: &a9, a4: -1, a5: 0, a6: &a10);
  else
    sub_10003A91(a1, a2, a3: &a9, a4: -1, a5: 0, a6: &a10);
  v12 = a9;
  v13 = 0;
  v14 = v16;
  do
  {
    if ( v13 == 4 )
    {
      *v12 = v11;
    }
    else if ( a3 != 0 && v13 == 5 )
    {
      *v12 = a3;
    }
    else
    {
      *v12 = *v14;
    }
    ++v13;
    ++v12;
    ++v14;
  }
  while ( v13 < 0xB );
  return a9;
}

===== sub_00F38 =====
__int64 __fastcall sub_10000F38(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        int a5,
        int a6,
        __int64 a7,
        __int64 a8,
        __int64 a9,
        __int64 a10)
{
  char v10; // bl
  char v12; // cl
  _BYTE *v13; // rax
  __int64 v14; // rdi
  __int64 v15; // rsi
  __int64 v16; // rdi
  __int64 v17; // rsi
  int v18; // r8d
  int v19; // r9d
  char v20; // cl
  _BYTE *v21; // rax
  __int64 v22; // rdi
  __int64 v23; // rsi
  char *v24; // rdi
  __int64 v25; // rsi
  int v26; // r9d
  _BYTE *v27; // rdx
  __int64 i; // r8
  char v29; // al
  char v30; // cl
  _BYTE *v31; // rax
  __int64 v32; // rdi
  __int64 v33; // rsi
  __int64 v34; // rsi
  int v35; // r8d
  int v36; // r9d
  char v37; // cl
  _BYTE *v38; // rax
  __int64 v39; // rdi
  __int64 v40; // rsi
  __int64 v41; // rdi
  __int64 v42; // rsi
  int v43; // r8d
  int v44; // r9d
  char v45; // cl
  _BYTE *v46; // rax
  __int64 v47; // rdi
  __int64 v48; // rsi
  __int64 v49; // rdi
  __int64 v50; // rsi
  int v51; // r8d
  int v52; // r9d
  _BYTE *v53; // rax
  __int64 v54; // rdi
  __int64 v55; // rsi
  __int64 v56; // rdi
  __int64 v57; // rsi
  int v58; // r8d
  int v59; // r9d
  char v60; // cl
  _BYTE *v61; // rax
  __int64 v62; // rdi
  __int64 v63; // rsi
  __int64 v65; // [rsp+0h] [rbp-100h]
  __int64 v66; // [rsp+0h] [rbp-100h]
  __int64 v67; // [rsp+0h] [rbp-100h]
  __int64 v68; // [rsp+0h] [rbp-100h]
  __int64 v69; // [rsp+0h] [rbp-100h]
  __int64 v70; // [rsp+0h] [rbp-100h]
  __int64 v71; // [rsp+0h] [rbp-100h]
  __int64 v72; // [rsp+8h] [rbp-F8h]
  __int64 v73; // [rsp+8h] [rbp-F8h]
  __int64 v74; // [rsp+8h] [rbp-F8h]
  __int64 v75; // [rsp+8h] [rbp-F8h]
  __int64 v76; // [rsp+8h] [rbp-F8h]
  __int64 v77; // [rsp+8h] [rbp-F8h]
  __int64 v78; // [rsp+8h] [rbp-F8h]
  _BYTE *v79; // [rsp+10h] [rbp-F0h]
  _BYTE *v80; // [rsp+10h] [rbp-F0h]
  _BYTE *v81; // [rsp+10h] [rbp-F0h]
  _BYTE *v82; // [rsp+10h] [rbp-F0h]
  _BYTE *v83; // [rsp+10h] [rbp-F0h]
  _BYTE *v84; // [rsp+10h] [rbp-F0h]
  _BYTE *v85; // [rsp+10h] [rbp-F0h]
  __int64 v86; // [rsp+18h] [rbp-E8h]
  __int64 v87; // [rsp+18h] [rbp-E8h]
  __int64 v88; // [rsp+18h] [rbp-E8h]
  __int64 v89; // [rsp+18h] [rbp-E8h]
  __int64 v90; // [rsp+18h] [rbp-E8h]
  __int64 v91; // [rsp+18h] [rbp-E8h]
  __int64 v92; // [rsp+18h] [rbp-E8h]
  __int64 v93; // [rsp+68h] [rbp-98h] BYREF
  __int64 v94; // [rsp+70h] [rbp-90h] BYREF
  _BYTE *v95; // [rsp+78h] [rbp-88h] BYREF
  _BYTE v96[48]; // [rsp+80h] [rbp-80h] BYREF
  int v97; // [rsp+B0h] [rbp-50h]
  __int64 v98; // [rsp+100h] [rbp+0h]

  a9 = a2;
  v10 = 0;
  a8 = -1;
  a10 = 0;
  v95 = nullptr;
  v94 = 0;
  v93 = 9381;
  v12 = 74;
  if ( MEMORY[0x7FFE026C] != 10 )
    v12 = 71;
  v13 = sub_10000E80(a1: a3, a2: a4, a3: 0, a4: v12, a5, a6, a7: v65, a8: v72, a9: v79, a10: v86);
  ((void (__fastcall *)(__int64, __int64, __int64, __int64 *, _QWORD, __int64 *))v13)(
    a1: v14,
    a2: v15,
    a3: 14,
    a4: &a10,
    a5: 0,
    a6: &v93);
  v20 = 40;
  if ( MEMORY[0x7FFE026C] != 10 )
    v20 = 37;
  v21 = sub_10000E80(a1: v16, a2: v17, a3: 0, a4: v20, a5: v18, a6: v19, a7: v66, a8: v73, a9: v80, a10: v87);
  ((void (__fastcall *)(__int64, __int64, __int64, __int64, _BYTE **, _QWORD))v21)(
    a1: v22,
    a2: v23,
    a3: -1,
    a4: a10,
    a5: &v95,
    a6: 0);
  v27 = v95;
  for ( i = 9381; i != 0; --i )
  {
    v29 = *v24++;
    *v27++ = v29;
  }
  v30 = 40;
  if ( MEMORY[0x7FFE026C] != 10 )
    v30 = 37;
  v31 = sub_10000E80(a1: (__int64)v24, a2: v25, a3: 0, a4: v30, a5: 0, a6: v26, a7: v67, a8: v74, a9: v81, a10: v88);
  ((void (__fastcall *)(__int64, __int64, __int64, __int64, __int64 *, _QWORD))v31)(
    a1: v32,
    a2: v33,
    a3: v33,
    a4: a10,
    a5: &v94,
    a6: 0);
  v37 = 0;
  if ( MEMORY[0x7FFE026C] == 10 )
  {
    switch ( MEMORY[0x7FFE0260] )
    {
      case 0x2800:
        v37 = -77;
        break;
      case 0x295A:
        v37 = -76;
        break;
      case 0x3839:
        v37 = -74;
        break;
      case 0x3AD7:
        v37 = -71;
        break;
      case 0x3FAB:
        v37 = -70;
        break;
      case 0x42EE:
        v37 = -69;
        break;
      case 0x4563:
        v37 = -68;
        break;
      case 0x47BA:
      case 0x47BB:
        v37 = -67;
        break;
      case 0x4A61:
      case 0x4A62:
      case 0x4A63:
      case 0x4A64:
        v37 = -63;
        break;
      case 0x55F0:
        v37 = -59;
        break;
      case 0x57DE:
      case 0x57F6:
      case 0x581D:
        v37 = -58;
        break;
      default:
        break;
    }
  }
  else
  {
    v37 = -91;
  }
  v38 = sub_10000E80(a1: 10240, a2: v34, a3: 0, a4: v37, a5: v35, a6: v36, a7: v68, a8: v75, a9: v82, a10: v89);
  ((void (__fastcall *)(__int64, __int64, __int64, __int64 *, _QWORD, __int64))v38)(
    a1: v39,
    a2: v40,
    a3: 0x1FFFFF,
    a4: &a8,
    a5: 0,
    a6: v40);
  v45 = 0;
  if ( MEMORY[0x7FFE026C] == 10 )
  {
    if ( MEMORY[0x7FFE0260] == (_DWORD)v41 )
    {
      v45 = -29;
    }
    else
    {
      switch ( MEMORY[0x7FFE0260] )
      {
        case 0x295A:
          v45 = -28;
          break;
        case 0x3839:
          v45 = -26;
          break;
        case 0x3AD7:
          v45 = -23;
          break;
        case 0x3FAB:
          v45 = -22;
          break;
        case 0x42EE:
          v45 = -21;
          break;
        case 0x4563:
          v45 = -20;
          break;
        case 0x47BA:
        case 0x47BB:
          v45 = -19;
          break;
        case 0x4A61:
        case 0x4A62:
        case 0x4A63:
        case 0x4A64:
          v45 = -14;
          break;
        case 0x55F0:
          v45 = -9;
          break;
        case 0x57DE:
        case 0x57F6:
        case 0x581D:
          v45 = -8;
          break;
        default:
          break;
      }
    }
  }
  else
  {
    v45 = -54;
  }
  v97 = 1048578;
  v46 = sub_10000E80(a1: v41, a2: v42, a3: 0, a4: v45, a5: v43, a6: v44, a7: v69, a8: v76, a9: v83, a10: v90);
  ((void (__fastcall *)(__int64, __int64, _BYTE *, __int64))v46)(a1: v47, a2: v48, a3: v96, a4: a8);
  v98 = v94;
  if ( MEMORY[0x7FFE026C] == 10 )
  {
    if ( MEMORY[0x7FFE0260] == (_DWORD)v49 )
    {
      v10 = 111;
    }
    else
    {
      switch ( MEMORY[0x7FFE0260] )
      {
        case 0x295A:
          v10 = 114;
          break;
        case 0x3839:
          v10 = 120;
          break;
        case 0x3AD7:
          v10 = 126;
          break;
        case 0x3FAB:
          v10 = -127;
          break;
        case 0x42EE:
          v10 = -125;
          break;
        case 0x4563:
          v10 = -124;
          break;
        case 0x47BA:
        case 0x47BB:
          v10 = -123;
          break;
        case 0x4A61:
        case 0x4A62:
        case 0x4A63:
        case 0x4A64:
          v10 = -117;
          break;
        case 0x55F0:
          v10 = -108;
          break;
        case 0x57DE:
        case 0x57F6:
        case 0x581D:
          v10 = -105;
          break;
        default:
          break;
      }
    }
  }
  else
  {
    v10 = 80;
  }
  v53 = sub_10000E80(a1: v49, a2: v50, a3: 1, a4: v10, a5: v51, a6: v52, a7: v70, a8: v77, a9: v84, a10: v91);
  ((void (__fastcall *)(__int64, __int64, _BYTE *, __int64))v53)(a1: v54, a2: v55, a3: v96, a4: a8);
  v60 = 82;
  if ( MEMORY[0x7FFE026C] != 10 )
    v60 = 79;
  v61 = sub_10000E80(a1: v56, a2: v57, a3: 0, a4: v60, a5: v58, a6: v59, a7: v71, a8: v78, a9: v85, a10: v92);
  return ((__int64 (__fastcall *)(__int64, __int64, _QWORD, __int64))v61)(a1: v62, a2: v63, a3: 0, a4: a8);
}

===== sub_01380 =====
__int64 __fastcall sub_10001380(__int64 a1, __int64 a2, __int64 a3, __int64 a4, int a5, int a6)
{
  char v7; // cl
  __int64 (__fastcall *v8)(__int64, __int64, __int64, __int64); // rax
  __int64 v9; // rdx
  __int64 v10; // rdi
  __int64 v11; // rsi
  __int64 v13; // [rsp+0h] [rbp-28h]
  __int64 v14; // [rsp+8h] [rbp-20h]
  _BYTE *v15; // [rsp+10h] [rbp-18h]
  __int64 v16; // [rsp+18h] [rbp-10h]

  v7 = 15;
  if ( MEMORY[0x7FFE026C] != 10 )
    v7 = 12;
  v8 = (__int64 (__fastcall *)(__int64, __int64, __int64, __int64))sub_10000E80(
                                                                     a1,
                                                                     a2,
                                                                     a3: 0,
                                                                     a4: v7,
                                                                     a5,
                                                                     a6,
                                                                     a7: v13,
                                                                     a8: v14,
                                                                     a9: v15,
                                                                     a10: v16);
  return v8(a1: v10, a2: v11, a3: v9, a4);
}

===== sub_013AC =====
__int64 __fastcall sub_100013AC(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int16 a4,
        __int64 a5,
        __int64 a6,
        int a7,
        unsigned __int64 a8,
        void *a9,
        __int64 a10)
{
  unsigned int v10; // ebx
  __int64 v12; // rax
  __int64 v13; // rdi
  __int16 *v14; // r14
  int v15; // eax
  __int64 v16; // rsi
  __int64 v18; // r11
  unsigned __int64 v19; // rcx
  void *v20; // rdi
  __int64 v21; // rdi
  __int64 v22; // rsi
  __int16 *v23; // r11
  __int64 v24; // rsi
  int v25; // r8d
  int v26; // r9d
  __int64 v27; // r11
  char v28; // cl
  _BYTE *v29; // rax
  __int64 v30; // rdi
  __int64 v31; // rsi
  __int64 v32; // rdi
  __int64 v33; // rsi
  int v34; // r8d
  int v35; // r9d
  char v36; // cl
  _BYTE *v37; // rax
  __int64 v38; // rdi
  __int64 v39; // rsi
  __int64 v40; // rdi
  __int64 v41; // rsi
  int v42; // r8d
  int v43; // r9d
  char v44; // cl
  _BYTE *v45; // rax
  __int64 v46; // rdi
  __int64 v47; // rsi
  unsigned int v48; // eax
  __int64 v49; // rdx
  __int64 v50; // rsi
  int v51; // r8d
  int v52; // r9d
  __int64 v53; // [rsp+0h] [rbp-79h]
  __int64 v54; // [rsp+0h] [rbp-79h]
  __int64 v55; // [rsp+0h] [rbp-79h]
  __int64 v56; // [rsp+8h] [rbp-71h]
  __int64 v57; // [rsp+8h] [rbp-71h]
  __int64 v58; // [rsp+8h] [rbp-71h]
  _BYTE *v59; // [rsp+10h] [rbp-69h]
  _BYTE *v60; // [rsp+10h] [rbp-69h]
  _BYTE *v61; // [rsp+10h] [rbp-69h]
  __int64 v62; // [rsp+18h] [rbp-61h]
  __int64 v63; // [rsp+18h] [rbp-61h]
  __int64 v64; // [rsp+18h] [rbp-61h]
  int v65; // [rsp+30h] [rbp-49h] BYREF
  int v66; // [rsp+34h] [rbp-45h]
  _BYTE v67[16]; // [rsp+38h] [rbp-41h] BYREF
  int v68; // [rsp+48h] [rbp-31h] BYREF
  __int64 v69; // [rsp+50h] [rbp-29h]
  _BYTE v70[8]; // [rsp+58h] [rbp-21h] BYREF
  unsigned int v71; // [rsp+60h] [rbp-19h]
  int v72; // [rsp+70h] [rbp-9h] BYREF
  __int64 v73; // [rsp+78h] [rbp-1h]
  int *v74; // [rsp+80h] [rbp+7h]
  int v75; // [rsp+88h] [rbp+Fh]
  __int64 v76; // [rsp+90h] [rbp+17h]
  __int64 v77; // [rsp+98h] [rbp+1Fh]

  v10 = 0;
  a10 = 0;
  a9 = nullptr;
  v12 = sub_1000B223();
  a8 = 16;
  v14 = (__int16 *)v12;
  if ( MEMORY[0x7FFE026C] == 10 )
    v15 = sub_10003A86(a1: v13, a2: -1, a3: &a9, a4: -1, a5: 0, a6: &a8);
  else
    v15 = sub_10003A91(a1: v13, a2: -1, a3: &a9, a4: -1, a5: 0, a6: &a8);
  if ( v15 < 0 )
    return 0;
  v18 = (__int64)a9;
  v19 = a8;
  v20 = a9;
  memset(a9, 0, a8);
  sub_10000D94(a1: (__int64)v20 + v19, a2: v16, a3: v14, a4: v18);
  sub_10000DCC(a1: v21, a2: v22, a3: v14 + 5, a4: v23);
  *(_WORD *)(v27 + 8) = a4;
  v68 = 1048590;
  memset(v67, 0, sizeof(v67));
  v69 = v27;
  v74 = &v68;
  v72 = 48;
  v73 = 0;
  v75 = 64;
  v76 = 0;
  v77 = 0;
  v28 = 51;
  if ( MEMORY[0x7FFE026C] != 10 )
    v28 = 48;
  v29 = sub_10000E80(a1: (__int64)&v68, a2: v24, a3: 0, a4: v28, a5: v25, a6: v26, a7: v53, a8: v56, a9: v59, a10: v62);
  if ( ((int (__fastcall *)(__int64, __int64, __int64, __int64 *, int *, _BYTE *))v29)(
         a1: v30,
         a2: v31,
         a3: 1048704,
         a4: &a10,
         a5: &v72,
         a6: v67) >= 0 )
  {
    memset(v67, 0, sizeof(v67));
    v36 = 73;
    if ( MEMORY[0x7FFE026C] != 10 )
      v36 = 70;
    v37 = sub_10000E80(
            a1: (__int64)&v68,
            a2: v33,
            a3: 0,
            a4: v36,
            a5: v34,
            a6: v35,
            a7: v54,
            a8: v57,
            a9: v60,
            a10: v63);
    if ( ((int (__fastcall *)(__int64, __int64, _BYTE *, __int64, int *, __int64))v37)(
           a1: v38,
           a2: v39,
           a3: v67,
           a4: a10,
           a5: &v65,
           a6: 8) < 0
      || (v66 & 2) != 0
      || (v66 & 4) != 0
      || (v66 & 8) != 0
      || v65 != 7 )
    {
      return 0;
    }
    v44 = 73;
    if ( MEMORY[0x7FFE026C] != 10 )
      v44 = 70;
    v45 = sub_10000E80(a1: v40, a2: v41, a3: 0, a4: v44, a5: v42, a6: v43, a7: v55, a8: v58, a9: v61, a10: v64);
    v48 = ((__int64 (__fastcall *)(__int64, __int64, _BYTE *, __int64, _BYTE *, __int64))v45)(
            a1: v46,
            a2: v47,
            a3: v67,
            a4: a10,
            a5: v70,
            a6: 544);
    sub_10001380(a1: v48, a2: v50, a3: v49, a4: a10, a5: v51, a6: v52);
    if ( (int)v32 < 0 )
      JUMPOUT(0x20001572);
    v10 = v71;
  }
  if ( MEMORY[0x7FFE026C] == 10 )
    sub_10003A9C(a1: v32, a2: v33, a3: &a9, a4: v33, a5: &a8, a6: 0x8000);
  else
    sub_10003AA7(a1: v32, a2: v33, a3: &a9, a4: v33, a5: &a8, a6: 0x8000);
  return v10;
}

===== sub_015B0 =====
char __fastcall sub_100015B0(
        __int64 a1,
        __int64 a2,
        int a3,
        int a4,
        int a5,
        int a6,
        int a7,
        __int64 a8,
        __int64 a9,
        __int64 a10)
{
  __int64 v10; // rbx
  __int64 v11; // rbp
  unsigned int v12; // ebx
  unsigned __int8 v13; // bp
  __int64 v14; // rdx
  __int64 v15; // rdi
  __int64 v16; // rsi
  int v17; // r8d
  int v18; // r9d
  __int64 (__fastcall *i)(__int64, __int64, __int64, int *); // r14
  __int64 (*v20)(void); // rax
  __int64 v21; // rdx
  __int64 v22; // rdi
  __int64 v23; // rsi
  unsigned int v24; // eax

  a8 = v10;
  a9 = v11;
  a10 = a2;
  v12 = 0;
  v13 = 0;
  for ( i = (__int64 (__fastcall *)(__int64, __int64, __int64, int *))sub_10000008(
                                                                        a1: a3,
                                                                        a2: a4,
                                                                        a3,
                                                                        a4: 1891665151,
                                                                        a5,
                                                                        a6);
        v13 < (unsigned int)v15;
        v12 += (unsigned __int8)(v24 + v24 / 0xFF) )
  {
    a7 = MEMORY[0x7FFE0320];
    if ( MEMORY[0x7FFE0320] == 0 )
    {
      v20 = (__int64 (*)(void))sub_10000008(a1: v15, a2: v16, a3: v14, a4: 1808716649, a5: v17, a6: v18);
      a7 = v20();
    }
    a7 = i(a1: v15, a2: v16, a3: v14, a4: &a7);
    v24 = i(a1: v22, a2: v23, a3: v21, a4: &a7);
    ++v13;
    v14 = 255 * (v24 / 0xFF);
  }
  return v12 % (unsigned int)v16;
}