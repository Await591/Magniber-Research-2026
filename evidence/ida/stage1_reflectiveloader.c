__int64 __fastcall sub_10000104(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        int a7,
        int a8,
        unsigned int a9,
        __int64 a10,
        __int64 a11)
{
  __int64 v11; // rax
  int v12; // esi
  unsigned __int64 v13; // r14
  __int64 v14; // r13
  int v15; // edx
  int v16; // edi
  int v17; // r8d
  int v18; // r9d
  void (__fastcall *v19)(__int64, __int64, __int64, _DWORD *); // rax
  __int64 v20; // rdx
  __int64 v21; // rdi
  __int64 v22; // rsi
  __int64 v23; // rdi
  __int64 v24; // rsi
  __int64 v25; // rsi
  void *v26; // r10
  unsigned __int64 v27; // rcx
  char *v28; // rdi
  int v29; // edi
  __int64 v30; // rsi
  int v31; // r8d
  int v32; // r9d
  __int64 v33; // r10
  int v34; // ecx
  __int64 (__fastcall *v35)(__int64, __int64, __int64, __int64 *, int *, _QWORD); // rax
  __int64 v36; // rdi
  __int64 v37; // rsi
  int v38; // eax
  int v39; // ecx
  __int64 v40; // rsi
  int v41; // r8d
  int v42; // r9d
  int v43; // edi
  void (__fastcall *v44)(__int64, __int64, __int64 *, _QWORD); // rax
  __int64 v45; // rdi
  __int64 v46; // rsi
  int v47; // edi
  int v48; // esi
  int v49; // r8d
  int v50; // r9d
  int v51; // ecx
  __int64 (__fastcall *v52)(__int64, __int64, __int64, __int64 *, int *, _QWORD); // rax
  __int64 v53; // rdi
  __int64 v54; // rsi
  __int64 v55; // rdi
  int (__fastcall *v56)(__int64, __int64, __int64, __int64 *, int *); // rax
  __int64 v57; // rdi
  __int64 v58; // rsi
  int v59; // ecx
  int v60; // r8d
  int v61; // r9d
  int (__fastcall *v62)(__int64, __int64, _QWORD, __int64); // rax
  __int64 v63; // rdi
  __int64 v64; // rsi
  int v65; // ecx
  int v66; // r8d
  int v67; // r9d
  void (__fastcall *v68)(__int64, __int64, __int64, __int64 *, int *, _QWORD); // rax
  __int64 v69; // rdi
  __int64 v70; // rsi
  int v71; // ecx
  int v72; // edi
  unsigned int v73; // esi
  int v74; // r8d
  int v75; // r9d
  unsigned int v76; // r14d
  void (__fastcall *v77)(__int64, _QWORD, _QWORD, __int64, _QWORD, unsigned int *); // rax
  __int64 v78; // rdi
  int v79; // ecx
  __int64 v80; // rdi
  __int64 v81; // rsi
  int v82; // r8d
  int v83; // r9d
  int v84; // eax
  unsigned int *v85; // rbx
  unsigned __int64 v86; // rcx
  char *v87; // rdi
  void *v88; // rdx
  int v89; // eax
  __int64 v90; // rax
  void (__fastcall *v91)(__int64, __int64, __int64, __int64 *, _QWORD *, _QWORD *); // rax
  __int64 v92; // rdi
  __int64 v93; // rsi
  __int64 (__fastcall *v94)(__int64, __int64, __int64, __int64, __int64 *); // rax
  __int64 v95; // rdi
  __int64 v96; // rsi
  int v97; // eax
  void (__fastcall *v98)(__int64, __int64, __int64, __int64, _DWORD *); // rax
  __int64 v99; // rdi
  __int64 v100; // rsi
  int v101; // edx
  __int64 v102; // r8
  int v103; // r9d
  int v104; // r14d
  unsigned int v105; // ebx
  __int64 v106; // rsi
  int v107; // r11d
  int v108; // eax
  char v109; // di
  _WORD *v110; // rdi
  unsigned int v111; // edx
  __int16 v112; // cx
  __int16 *v113; // rdx
  __int16 *i; // rdi
  __int16 v115; // cx
  __int16 *v116; // rcx
  __int16 v117; // ax
  __int16 *v118; // r8
  __int16 v119; // ax
  unsigned int v120; // r9d
  int v121; // r10d
  _BYTE *v122; // r14
  __int64 v123; // r11
  unsigned int v124; // eax
  __int64 v125; // rdi
  __int64 v126; // rdi
  __int64 v127; // rsi
  int v128; // esi
  int v129; // r8d
  int v130; // r9d
  int v131; // r11d
  unsigned int v132; // r14d
  int *v133; // rdi
  unsigned __int8 v134; // al
  __int16 v135; // dx
  __int64 v136; // rax
  __int64 v137; // r14
  __int64 v138; // rsi
  _WORD *v139; // rdi
  __int64 v140; // rsi
  __int64 v141; // r15
  __int64 v142; // rsi
  __int64 v143; // rsi
  int v144; // ecx
  _WORD *v145; // rdi
  __int64 v146; // rsi
  int v147; // r8d
  int v148; // r9d
  __int64 (__fastcall *v149)(__int64, __int64, _QWORD, __int64); // rax
  __int64 v150; // rdi
  __int64 v151; // rsi
  __int64 v153; // [rsp+0h] [rbp-100h]
  __int64 v154; // [rsp+0h] [rbp-100h]
  __int64 v155; // [rsp+0h] [rbp-100h]
  __int64 v156; // [rsp+0h] [rbp-100h]
  __int64 v157; // [rsp+0h] [rbp-100h]
  __int64 v158; // [rsp+0h] [rbp-100h]
  __int64 v159; // [rsp+0h] [rbp-100h]
  __int64 v160; // [rsp+8h] [rbp-F8h]
  __int64 v161; // [rsp+8h] [rbp-F8h]
  __int64 v162; // [rsp+8h] [rbp-F8h]
  __int64 v163; // [rsp+8h] [rbp-F8h]
  __int64 v164; // [rsp+8h] [rbp-F8h]
  __int64 v165; // [rsp+8h] [rbp-F8h]
  __int64 v166; // [rsp+8h] [rbp-F8h]
  __int64 v167; // [rsp+10h] [rbp-F0h]
  __int64 v168; // [rsp+10h] [rbp-F0h]
  __int64 v169; // [rsp+10h] [rbp-F0h]
  __int64 v170; // [rsp+18h] [rbp-E8h]
  int v171; // [rsp+18h] [rbp-E8h]
  int v172; // [rsp+18h] [rbp-E8h]
  unsigned __int64 v173; // [rsp+40h] [rbp-C0h] BYREF
  __int64 v174; // [rsp+48h] [rbp-B8h] BYREF
  char *v175; // [rsp+50h] [rbp-B0h] BYREF
  unsigned __int64 v176; // [rsp+58h] [rbp-A8h] BYREF
  __int64 v177; // [rsp+60h] [rbp-A0h] BYREF
  _DWORD v178[6]; // [rsp+68h] [rbp-98h] BYREF
  __int16 v179; // [rsp+80h] [rbp-80h]
  unsigned int *v180; // [rsp+88h] [rbp-78h] BYREF
  unsigned __int64 v181; // [rsp+90h] [rbp-70h] BYREF
  _QWORD v182[3]; // [rsp+98h] [rbp-68h] BYREF
  int v183; // [rsp+B0h] [rbp-50h] BYREF
  __int64 v184; // [rsp+B8h] [rbp-48h]
  _QWORD v185[7]; // [rsp+C0h] [rbp-40h] BYREF
  __int64 v186; // [rsp+F8h] [rbp-8h] BYREF
  __int64 v187; // [rsp+100h] [rbp+0h] BYREF
  int v188; // [rsp+108h] [rbp+8h] BYREF
  __int64 v189; // [rsp+110h] [rbp+10h]
  int *v190; // [rsp+118h] [rbp+18h]
  int v191; // [rsp+120h] [rbp+20h]
  __int64 v192; // [rsp+128h] [rbp+28h]
  __int64 v193; // [rsp+130h] [rbp+30h]
  _WORD v194[26]; // [rsp+138h] [rbp+38h] BYREF
  int v195; // [rsp+16Ch] [rbp+6Ch] BYREF
  _BYTE v196[128]; // [rsp+170h] [rbp+70h] BYREF
  _DWORD v197[12]; // [rsp+1F0h] [rbp+F0h] BYREF
  _WORD v198[128]; // [rsp+220h] [rbp+120h] BYREF
  _BYTE v199[576]; // [rsp+320h] [rbp+220h] BYREF

  v175 = nullptr;
  v180 = nullptr;
  v173 = 0;
  a8 = 0;
  a7 = 0;
  v11 = sub_1000B223();
  v178[0] = 6553697;
  v13 = (unsigned int)(v12 + 118);
  v14 = v11;
  v177 = v11;
  v178[1] = 6357110;
  v178[2] = 6881392;
  v178[3] = 3276851;
  v178[4] = 6553646;
  v178[5] = 7077996;
  v179 = v12;
  v19 = (void (__fastcall *)(__int64, __int64, __int64, _DWORD *))sub_10000008(
                                                                    a1: v16,
                                                                    a2: v12,
                                                                    a3: v15,
                                                                    a4: 131495756,
                                                                    a5: v17,
                                                                    a6: v18);
  v19(a1: v21, a2: v22, a3: v20, a4: v178);
  v176 = v13;
  if ( MEMORY[0x7FFE026C] == 10 )
    sub_10003A86(a1: v23, a2: v24, a3: &v175, a4: -1, a5: 0, a6: &v176);
  else
    sub_10003A91(a1: v23, a2: v24, a3: &v175, a4: -1, a5: 0, a6: &v176);
  v26 = v175;
  v27 = v176;
  v28 = v175;
  memset(v175, 0, v176);
  sub_10000D94(a1: &v28[v27], a2: v25, a3: v14 + 115, a4: v26);
  v183 = 7733364;
  v184 = v33;
  v188 = 48;
  v190 = &v183;
  v189 = v30;
  v191 = 64;
  v192 = v30;
  v193 = v30;
  LOBYTE(v34) = v30;
  if ( MEMORY[0x7FFE026C] == 10 )
  {
    switch ( MEMORY[0x7FFE0260] )
    {
      case 0x2800:
        LOBYTE(v34) = -89;
        break;
      case 0x295A:
        LOBYTE(v34) = -88;
        break;
      case 0x3839:
        LOBYTE(v34) = -87;
        break;
      case 0x3AD7:
        LOBYTE(v34) = -84;
        break;
      case 0x3FAB:
        LOBYTE(v34) = -83;
        break;
      case 0x42EE:
      case 0x4563:
        LOBYTE(v34) = -82;
        break;
      case 0x47BA:
      case 0x47BB:
        LOBYTE(v34) = -81;
        break;
      case 0x4A61:
      case 0x4A62:
      case 0x4A63:
      case 0x4A64:
        LOBYTE(v34) = -77;
        break;
      case 0x55F0:
        LOBYTE(v34) = -74;
        break;
      case 0x57DE:
      case 0x57F6:
      case 0x581D:
        LOBYTE(v34) = -73;
        break;
      default:
        break;
    }
  }
  else
  {
    LOBYTE(v34) = -102;
  }
  v35 = (__int64 (__fastcall *)(__int64, __int64, __int64, __int64 *, int *, _QWORD))sub_10000E80(
                                                                                       a1: v29,
                                                                                       a2: v30,
                                                                                       a3: 0,
                                                                                       a4: v34,
                                                                                       a5: v31,
                                                                                       a6: v32,
                                                                                       a7: v153,
                                                                                       a8: v160);
  v38 = v35(a1: v36, a2: v37, a3: 2031617, a4: &v174, a5: &v188, a6: 0);
  v43 = -1073741771;
  if ( v38 == -1073741771 )
  {
    do
    {
      v187 = -50000000;
      LOBYTE(v39) = 52;
      if ( MEMORY[0x7FFE026C] != 10 )
        LOBYTE(v39) = 49;
      v44 = (void (__fastcall *)(__int64, __int64, __int64 *, _QWORD))sub_10000E80(
                                                                        a1: v43,
                                                                        a2: v40,
                                                                        a3: 0,
                                                                        a4: v39,
                                                                        a5: v41,
                                                                        a6: v42,
                                                                        a7: v154,
                                                                        a8: v161);
      v44(a1: v45, a2: v46, a3: &v187, a4: 0);
      LOBYTE(v51) = v48;
      if ( MEMORY[0x7FFE026C] == 10 )
      {
        switch ( MEMORY[0x7FFE0260] )
        {
          case 0x2800:
            LOBYTE(v51) = -89;
            break;
          case 0x295A:
            LOBYTE(v51) = -88;
            break;
          case 0x3839:
            LOBYTE(v51) = -87;
            break;
          case 0x3AD7:
            LOBYTE(v51) = -84;
            break;
          case 0x3FAB:
            LOBYTE(v51) = -83;
            break;
          case 0x42EE:
          case 0x4563:
            LOBYTE(v51) = -82;
            break;
          case 0x47BA:
          case 0x47BB:
            LOBYTE(v51) = -81;
            break;
          case 0x4A61:
          case 0x4A62:
          case 0x4A63:
          case 0x4A64:
            LOBYTE(v51) = -77;
            break;
          case 0x55F0:
            LOBYTE(v51) = -74;
            break;
          case 0x57DE:
          case 0x57F6:
          case 0x581D:
            LOBYTE(v51) = -73;
            break;
          default:
            break;
        }
      }
      else
      {
        LOBYTE(v51) = -102;
      }
      v52 = (__int64 (__fastcall *)(__int64, __int64, __int64, __int64 *, int *, _QWORD))sub_10000E80(
                                                                                           a1: v47,
                                                                                           a2: v48,
                                                                                           a3: 0,
                                                                                           a4: v51,
                                                                                           a5: v49,
                                                                                           a6: v50,
                                                                                           a7: v155,
                                                                                           a8: v162);
      v38 = v52(a1: v53, a2: v54, a3: 2031617, a4: &v174, a5: &v188, a6: 0);
    }
    while ( v38 == v43 );
    v14 = v177;
  }
  v55 = 32;
  if ( v38 < 0 )
  {
    LOBYTE(v39) = v40;
    if ( MEMORY[0x7FFE026C] == 10 )
    {
      switch ( MEMORY[0x7FFE0260] )
      {
        case 0x2800:
          LOBYTE(v39) = 16;
          break;
        case 0x295A:
          LOBYTE(v39) = 19;
          break;
        case 0x3839:
          LOBYTE(v39) = 21;
          break;
        case 0x3AD7:
          LOBYTE(v39) = 25;
          break;
        case 0x3FAB:
          LOBYTE(v39) = 27;
          break;
        case 0x42EE:
          LOBYTE(v39) = 29;
          break;
        case 0x4563:
          LOBYTE(v39) = 30;
          break;
        case 0x47BA:
        case 0x47BB:
          LOBYTE(v39) = 31;
          break;
        case 0x4A61:
        case 0x4A62:
        case 0x4A63:
        case 0x4A64:
          LOBYTE(v39) = 36;
          break;
        case 0x55F0:
          LOBYTE(v39) = 42;
          break;
        case 0x57DE:
        case 0x57F6:
        case 0x581D:
          LOBYTE(v39) = 44;
          break;
        default:
          break;
      }
    }
    else
    {
      LOBYTE(v39) = -10;
    }
    v56 = (int (__fastcall *)(__int64, __int64, __int64, __int64 *, int *))sub_10000E80(
                                                                             a1: 32,
                                                                             a2: v40,
                                                                             a3: 1,
                                                                             a4: v39,
                                                                             a5: v41,
                                                                             a6: v42,
                                                                             a7: v154,
                                                                             a8: v161);
    if ( v56(a1: v57, a2: v58, a3: 2031617, a4: &v174, a5: &v188) >= 0 )
    {
      LOBYTE(v59) = v55;
      if ( MEMORY[0x7FFE026C] != 10 )
        LOBYTE(v59) = 29;
      v62 = (int (__fastcall *)(__int64, __int64, _QWORD, __int64))sub_10000E80(
                                                                     a1: v55,
                                                                     a2: v40,
                                                                     a3: 0,
                                                                     a4: v59,
                                                                     a5: v60,
                                                                     a6: v61,
                                                                     a7: v154,
                                                                     a8: v161);
      if ( v62(a1: v63, a2: v64, a3: 0, a4: v174) >= 0 )
      {
        LOBYTE(v65) = v40;
        if ( MEMORY[0x7FFE026C] == 10 )
        {
          switch ( MEMORY[0x7FFE0260] )
          {
            case 0x2800:
              LOBYTE(v65) = -89;
              break;
            case 0x295A:
              LOBYTE(v65) = -88;
              break;
            case 0x3839:
              LOBYTE(v65) = -87;
              break;
            case 0x3AD7:
              LOBYTE(v65) = -84;
              break;
            case 0x3FAB:
              LOBYTE(v65) = -83;
              break;
            case 0x42EE:
            case 0x4563:
              LOBYTE(v65) = -82;
              break;
            case 0x47BA:
            case 0x47BB:
              LOBYTE(v65) = -81;
              break;
            case 0x4A61:
            case 0x4A62:
            case 0x4A63:
            case 0x4A64:
              LOBYTE(v65) = -77;
              break;
            case 0x55F0:
              LOBYTE(v65) = -74;
              break;
            case 0x57DE:
            case 0x57F6:
            case 0x581D:
              LOBYTE(v65) = -73;
              break;
            default:
              break;
          }
        }
        else
        {
          LOBYTE(v65) = -102;
        }
        v68 = (void (__fastcall *)(__int64, __int64, __int64, __int64 *, int *, _QWORD))sub_10000E80(
                                                                                          a1: v55,
                                                                                          a2: v40,
                                                                                          a3: 0,
                                                                                          a4: v65,
                                                                                          a5: v66,
                                                                                          a6: v67,
                                                                                          a7: v154,
                                                                                          a8: v161);
        v68(a1: v69, a2: v70, a3: 2031617, a4: &v174, a5: &v188, a6: 0);
      }
    }
  }
  if ( MEMORY[0x7FFE026C] == 10 )
    sub_10003A9C(a1: v55, a2: v40, a3: &v175, a4: -1, a5: &v176, a6: 0x8000);
  else
    sub_10003AA7(a1: v55, a2: v40, a3: &v175, a4: -1, a5: &v176, a6: 0x8000);
  v76 = v73;
  LOBYTE(v71) = 54;
  if ( MEMORY[0x7FFE026C] != 10 )
    LOBYTE(v71) = 51;
  v77 = (void (__fastcall *)(__int64, _QWORD, _QWORD, __int64, _QWORD, unsigned int *))sub_10000E80(
                                                                                         a1: v72,
                                                                                         a2: v73,
                                                                                         a3: 0,
                                                                                         a4: v71,
                                                                                         a5: v74,
                                                                                         a6: v75,
                                                                                         a7: v154,
                                                                                         a8: v161);
  v77(a1: v78, a2: v77, a3: 0, a4: 5, a5: 0, a6: &a9);
  if ( a9 != 0 )
  {
    v181 = a9;
    v84 = MEMORY[0x7FFE026C] == 10
        ? sub_10003A86(a1: v80, a2: v81, a3: &v180, a4: -1, a5: 0, a6: &v181)
        : sub_10003A91(a1: v80, a2: v81, a3: &v180, a4: -1, a5: 0, a6: &v181);
    if ( v84 >= 0 )
    {
      v85 = v180;
      v86 = v181;
      v87 = (char *)v180;
      v88 = v180;
      memset(v180, 0, v181);
      v89 = ((__int64 (__fastcall *)(char *, __int64, void *, __int64, _QWORD, unsigned int *))v81)(
              a1: &v87[v86],
              a2: v81,
              a3: v88,
              a4: 5,
              a5: a9,
              a6: &a9);
      if ( a9 != 0 && v89 >= 0 && v85 != nullptr )
      {
        v81 = 2147353196;
        do
        {
          if ( v76 >= 3 )
            break;
          if ( *((_WORD *)v85 + 28) > 6u )
          {
            v90 = *((_QWORD *)v85 + 10);
            v177 = -1;
            LODWORD(v185[0]) = 48;
            memset(&v185[1], 0, 20);
            v182[0] = v90;
            v185[4] = 0;
            v185[5] = 0;
            v182[1] = 0;
            LOBYTE(v79) = 38;
            if ( *(_DWORD *)v81 != 10 )
              LOBYTE(v79) = 35;
            v91 = (void (__fastcall *)(__int64, __int64, __int64, __int64 *, _QWORD *, _QWORD *))sub_10000E80(
                                                                                                   a1: v80,
                                                                                                   a2: v81,
                                                                                                   a3: 0,
                                                                                                   a4: v79,
                                                                                                   a5: v82,
                                                                                                   a6: v83,
                                                                                                   a7: v156,
                                                                                                   a8: v163);
            v91(a1: v92, a2: v93, a3: 0x1FFFFF, a4: &v177, a5: v185, a6: v182);
            LODWORD(v80) = v177;
            if ( v177 != -1 )
            {
              LOBYTE(v79) = 25;
              if ( *(_DWORD *)v81 != 10 )
                LOBYTE(v79) = 22;
              v94 = (__int64 (__fastcall *)(__int64, __int64, __int64, __int64, __int64 *))sub_10000E80(
                                                                                             a1: v177,
                                                                                             a2: v81,
                                                                                             a3: 0,
                                                                                             a4: v79,
                                                                                             a5: v82,
                                                                                             a6: v83,
                                                                                             a7: v156,
                                                                                             a8: v163);
              v97 = v94(a1: v95, a2: v96, a3: 26, a4: v95, a5: &v186);
              if ( v186 == 0 || v97 < 0 )
              {
                sub_10000F38(
                  a1: v80,
                  a2: v81,
                  a3: v14 + 4009,
                  a4: v80,
                  a5: v82,
                  a6: v83,
                  a7: v156,
                  a8: v163,
                  a9: v167,
                  a10: v170);
                ++v76;
              }
            }
          }
          if ( *v85 == 0 )
            break;
          v85 = (unsigned int *)((char *)v85 + *v85);
        }
        while ( v85 != nullptr );
      }
    }
  }
  LOBYTE(v79) = 25;
  if ( MEMORY[0x7FFE026C] != 10 )
    LOBYTE(v79) = 22;
  v98 = (void (__fastcall *)(__int64, __int64, __int64, __int64, _DWORD *))sub_10000E80(
                                                                             a1: v80,
                                                                             a2: v81,
                                                                             a3: 0,
                                                                             a4: v79,
                                                                             a5: v82,
                                                                             a6: v83,
                                                                             a7: v156,
                                                                             a8: v163);
  v98(a1: v99, a2: v100, a3: 23, a4: -1, a5: v197);
  v104 = v197[0];
  v105 = 0;
  memset(v199, 0, 0x200u);
  LODWORD(v106) = 0;
  v107 = 1;
  memset(v185, 0, 0x34u);
  do
  {
    if ( _bittest(&v104, (unsigned __int8)v106) )
    {
      v108 = sub_100013AC(
               a1: (int)v106 + 65,
               a2: v106,
               a3: v101,
               a4: (unsigned __int16)(v106 + 65),
               a5: v102,
               a6: v103,
               a7: v157,
               a8: v164,
               a9: v167,
               a10: v170);
      LODWORD(v102) = v108;
      if ( v108 != 0 )
      {
        *((_BYTE *)v185 + 2 * v105) = v109;
        if ( v108 == -1 )
        {
          v107 = 1;
        }
        else
        {
          memset(v182, 0, sizeof(v182));
          v110 = v182;
          do
          {
            v111 = (unsigned int)v102 / 0xA;
            v112 = *(_WORD *)(v14 + 2LL * ((unsigned int)v102 % 0xA) + 69);
            v102 = (unsigned int)v102 / 0xA;
            *v110++ = v112;
          }
          while ( v111 != 0 );
          v113 = v110 - 1;
          *v110 = 0;
          for ( i = (__int16 *)v182; v113 > i; --v113 )
          {
            v115 = *v113;
            *v113 = *i;
            *i++ = v115;
          }
          v116 = (__int16 *)v199;
          do
            v117 = *v116++;
          while ( v117 != 0 );
          if ( ((char *)v116 - v199) >> 1 == 1 )
            sub_10000D94(a1: i, a2: v106, a3: v182, a4: v199);
          else
            sub_10000DCC(a1: i, a2: v106, a3: v182, a4: v199, a5: v102);
        }
        v105 += v107;
      }
      else
      {
        v107 = 1;
      }
    }
    LODWORD(v106) = v107 + v106;
  }
  while ( (unsigned int)v106 < 0x1A );
  memset(v198, 0, sizeof(v198));
  *((_WORD *)v185 + v105) = 0;
  v118 = (__int16 *)v199;
  memset(v196, 0, sizeof(v196));
  do
    v119 = *v118++;
  while ( v119 != 0 );
  v120 = 0;
  if ( (unsigned int)(((char *)v118 - v199) >> 1) - v107 <= 0x20 )
    JUMPOUT(0x20000966);
  v121 = 2;
  v122 = v196;
  v123 = 0;
  do
  {
    ++v123;
    v125 = (v121 - 1) % 0x20u;
    v124 = v121;
    LOBYTE(v125) = v199[2 * (++v121 % 0x20u)] + v199[2 * v125];
    LOBYTE(v125) = LOBYTE(v198[v123 + 127]) + v199[2 * (v124 % 0x20)] + v125;
    *(_WORD *)((char *)&v197[11] + v123 * 2 + 2) = *(_WORD *)(v14
                                                            + 2LL * ((~(_BYTE)v125 * ((_BYTE)v120++ + 1)) & 0xF)
                                                            + 18);
    *v122++ = *(_BYTE *)((((_BYTE)v120 * ~(_BYTE)v125) & 0xF) + v14 + 52);
  }
  while ( v120 < 0x20 );
  v198[v120] = 0;
  v196[v120] = 0;
  sub_10000DCC(a1: v125, a2: v105, a3: v14 + 91, a4: v198, a5: 32);
  sub_10000E30(a1: v126, a2: v127, a3: v14 + 107, a4: v196);
  v132 = v105;
  memset(v194, 0, sizeof(v194));
  v133 = &v195;
  if ( v105 != 0 )
  {
    do
    {
      v134 = sub_100015B0(
               a1: (_DWORD)v133,
               a2: v128,
               a3: v131,
               a4: v105,
               a5: v129,
               a6: v130,
               a7: v157,
               a8: v164,
               a9: v167,
               a10: v170);
      v135 = *((_WORD *)v185 + v134);
      if ( v135 != 0 )
      {
        *((_WORD *)v185 + v134) = 0;
        v136 = v105 - v132--;
        v194[v136] = v135;
      }
      v131 = 1;
    }
    while ( v132 != 0 );
  }
  v137 = v14 + 10;
  sub_10002868(
    a1: (_DWORD)v133,
    a2: v128,
    a3: (unsigned int)v198,
    a4: v14 + 10,
    a5: (unsigned int)v196,
    a6: 1,
    a7: v157,
    a8: v164,
    a9: v167,
    a10: v170,
    a11: (__int64)&v173,
    a12: (__int64)&a8,
    a13: (__int64)&a7);
  memset(&a10, 0, sizeof(a10));
  sub_10000D94(a1: &a11, a2: v138, a3: v14 + 10, a4: &a10);
  if ( v105 != 0 )
  {
    v141 = v140;
    v139 = v194;
    v142 = 1;
    do
    {
      if ( *v139 != 67 )
      {
        LOWORD(a10) = *v139;
        sub_10002868(
          a1: (_DWORD)v139,
          a2: v142,
          a3: (unsigned int)v198,
          a4: (unsigned int)&a10,
          a5: (unsigned int)v196,
          a6: v142,
          a7: v158,
          a8: v165,
          a9: v168,
          a10: v171,
          a11: (__int64)&v173,
          a12: (__int64)&a8,
          a13: (__int64)&a7);
      }
      ++v139;
      v141 -= v142;
    }
    while ( v141 != 0 );
    LODWORD(v140) = v105;
  }
  sub_10002868(
    a1: (_DWORD)v139,
    a2: v140,
    a3: (unsigned int)v198,
    a4: v137,
    a5: (unsigned int)v196,
    a6: 0,
    a7: v158,
    a8: v165,
    a9: v168,
    a10: v171,
    a11: (__int64)&v173,
    a12: (__int64)&a8,
    a13: (__int64)&a7);
  memset(&a10, 0, sizeof(a10));
  sub_10000D94(a1: &a11, a2: v143, a3: v137, a4: &a10);
  if ( v105 != 0 )
  {
    v145 = v194;
    do
    {
      if ( *v145 != 67 )
      {
        LOWORD(a10) = *v145;
        sub_10002868(
          a1: (_DWORD)v145,
          a2: v146,
          a3: (unsigned int)v198,
          a4: (unsigned int)&a10,
          a5: (unsigned int)v196,
          a6: 0,
          a7: v159,
          a8: v166,
          a9: v169,
          a10: v172,
          a11: (__int64)&v173,
          a12: (__int64)&a8,
          a13: (__int64)&a7);
      }
      ++v145;
      --v146;
    }
    while ( v146 != 0 );
  }
  if ( v173 > 0xF4240 )
    sub_100036E4(
      a1: (_DWORD)v145,
      a2: v146,
      a3: v105,
      a4: (unsigned int)v196,
      a5: a8,
      a6: a7,
      a7: v159,
      a8: v166,
      a9: v169,
      a10: v172,
      a11: v173);
  LOBYTE(v144) = 32;
  if ( MEMORY[0x7FFE026C] != 10 )
    LOBYTE(v144) = 29;
  v149 = (__int64 (__fastcall *)(__int64, __int64, _QWORD, __int64))sub_10000E80(
                                                                      a1: (_DWORD)v145,
                                                                      a2: v146,
                                                                      a3: 0,
                                                                      a4: v144,
                                                                      a5: v147,
                                                                      a6: v148,
                                                                      a7: v159,
                                                                      a8: v166);
  return v149(a1: v150, a2: v151, a3: 0, a4: v174);
}