===== sub_02868 =====
_DWORD *__fastcall sub_10002868(
        __int64 a1,
        __int64 a2,
        int a3,
        __int16 *a4,
        int a5,
        int a6,
        __int64 a7,
        __int64 a8,
        __int64 a9,
        int a10,
        _QWORD *a11,
        _DWORD *a12,
        _DWORD *a13)
{
  int v13; // edx
  int v14; // edi
  int v15; // esi
  int v16; // r8d
  int v17; // r9d
  __int16 *v18; // rdi
  __int16 *v20; // rcx
  __int16 v21; // ax
  __int64 v22; // rsi
  int v23; // eax
  __int64 v24; // rsi
  __int64 v25; // r11
  unsigned __int64 v26; // rcx
  void *v27; // rdi
  __int64 v28; // rdi
  __int64 v29; // rsi
  __int16 *v30; // r11
  int v31; // r8d
  int v32; // r9d
  __int16 v33; // si
  __int64 v34; // r11
  char v35; // cl
  _BYTE *v36; // rax
  __int64 v37; // rdi
  __int64 v38; // rsi
  __int64 v39; // rdi
  __int64 v40; // rsi
  int v41; // eax
  int v42; // esi
  int v43; // r9d
  _BYTE *v44; // rdx
  int v45; // ecx
  int v46; // edi
  __int64 v47; // rdx
  __int64 v48; // rdi
  __int64 v49; // rsi
  int v50; // r8d
  int v51; // r9d
  __int64 v52; // rax
  int v53; // eax
  __int64 v54; // rsi
  unsigned __int16 *v55; // r8
  unsigned int v56; // r9d
  unsigned __int16 *v57; // rcx
  __int64 v58; // rdx
  signed __int64 v59; // rdi
  __int64 v60; // rdi
  __int64 v61; // rdi
  __int64 v62; // rdi
  int v63; // eax
  __int64 v64; // rsi
  __int64 v65; // r11
  unsigned __int64 v66; // rcx
  void *v67; // rdi
  __int64 v68; // rdi
  __int64 v69; // rsi
  __int16 *v70; // r11
  __int64 v71; // rdi
  __int64 v72; // rsi
  __int16 *v73; // r11
  int v74; // edi
  int v75; // esi
  int v76; // r11d
  __int64 v77; // rdi
  __int64 v78; // rsi
  int v79; // eax
  int v80; // eax
  __int64 v81; // rdi
  __int64 v82; // rsi
  int v83; // eax
  __int64 v84; // rsi
  __int64 v85; // r11
  unsigned __int64 v86; // rcx
  void *v87; // rdi
  __int64 v88; // rdi
  __int64 v89; // rsi
  __int16 *v90; // r11
  int v91; // edi
  int v92; // esi
  int v93; // r9d
  int v94; // r11d
  int v95; // eax
  __int64 v96; // rdi
  __int64 v97; // rsi
  int v98; // eax
  __int64 v99; // rsi
  void *v100; // rdx
  unsigned __int64 v101; // rcx
  __int64 v102; // rdi
  int i; // ecx
  __int64 v104; // rax
  int v105; // eax
  __int64 v106; // rsi
  __int16 *v107; // r8
  __int64 v108; // rdx
  char *v109; // r9
  __int16 *j; // rcx
  __int64 v111; // rdi
  int v112; // eax
  __int64 v113; // rsi
  __int64 v114; // r11
  unsigned __int64 v115; // rcx
  void *v116; // rdi
  __int64 v117; // rdi
  __int64 v118; // rsi
  __int16 *v119; // r11
  __int64 v120; // rdi
  __int64 v121; // rsi
  __int16 *v122; // r11
  int v123; // edi
  int v124; // esi
  int v125; // r11d
  __int64 v126; // rdi
  __int64 v127; // rsi
  int v128; // eax
  __int64 v129; // rsi
  __int64 v130; // r11
  unsigned __int64 v131; // rcx
  void *v132; // rdi
  __int64 v133; // rdi
  __int64 v134; // rsi
  __int16 *v135; // r11
  int v136; // edi
  int v137; // esi
  int v138; // r9d
  int v139; // r11d
  int v140; // eax
  int v141; // eax
  int v142; // eax
  int v143; // eax
  __int64 v144; // rdx
  __int64 v145; // rdi
  __int64 v146; // rsi
  int v147; // r8d
  int v148; // r9d
  int v149; // esi
  int v150; // r8d
  int v151; // r9d
  int v152; // edi
  int v153; // edx
  __int64 v154; // [rsp+0h] [rbp-100h]
  __int64 v155; // [rsp+0h] [rbp-100h]
  __int64 v156; // [rsp+0h] [rbp-100h]
  __int64 v157; // [rsp+8h] [rbp-F8h]
  __int64 v158; // [rsp+8h] [rbp-F8h]
  __int64 v159; // [rsp+8h] [rbp-F8h]
  _BYTE *v160; // [rsp+10h] [rbp-F0h]
  __int64 v161; // [rsp+10h] [rbp-F0h]
  __int64 v162; // [rsp+10h] [rbp-F0h]
  __int64 v163; // [rsp+18h] [rbp-E8h]
  __int64 v164; // [rsp+18h] [rbp-E8h]
  void *v165; // [rsp+60h] [rbp-A0h] BYREF
  unsigned __int64 v166; // [rsp+68h] [rbp-98h] BYREF
  int v167; // [rsp+70h] [rbp-90h] BYREF
  __int16 *v168; // [rsp+78h] [rbp-88h] BYREF
  char *v169; // [rsp+80h] [rbp-80h] BYREF
  unsigned int v170; // [rsp+88h] [rbp-78h]
  unsigned __int64 v171; // [rsp+90h] [rbp-70h] BYREF
  unsigned __int64 v172; // [rsp+98h] [rbp-68h] BYREF
  int v173; // [rsp+A0h] [rbp-60h]
  int v174; // [rsp+A4h] [rbp-5Ch] BYREF
  __int16 *v175; // [rsp+A8h] [rbp-58h]
  unsigned __int16 *v176; // [rsp+B0h] [rbp-50h]
  _BYTE *v177; // [rsp+B8h] [rbp-48h]
  __int64 v178; // [rsp+C0h] [rbp-40h] BYREF
  __int64 v179; // [rsp+C8h] [rbp-38h] BYREF
  void *v180; // [rsp+D0h] [rbp-30h] BYREF
  unsigned __int64 v181; // [rsp+D8h] [rbp-28h] BYREF
  __int64 v182; // [rsp+E0h] [rbp-20h]
  char *v183; // [rsp+E8h] [rbp-18h]
  _QWORD v184[2]; // [rsp+F0h] [rbp-10h] BYREF
  char *v185; // [rsp+100h] [rbp+0h] BYREF
  _WORD v186[4]; // [rsp+108h] [rbp+8h] BYREF
  __int64 v187; // [rsp+110h] [rbp+10h]
  __int64 v188; // [rsp+118h] [rbp+18h]
  int v189; // [rsp+120h] [rbp+20h] BYREF
  __int64 v190; // [rsp+128h] [rbp+28h]
  _WORD *v191; // [rsp+130h] [rbp+30h]
  int v192; // [rsp+138h] [rbp+38h]
  __int64 v193; // [rsp+140h] [rbp+40h]
  __int64 v194; // [rsp+148h] [rbp+48h]

  v178 = -1;
  v184[0] = 0;
  v184[1] = 0;
  v169 = nullptr;
  v168 = nullptr;
  v165 = nullptr;
  v180 = nullptr;
  v173 = 0;
  v179 = 0;
  v167 = 0;
  v174 = 0;
  v175 = (__int16 *)sub_1000B223(a1: a4);
  if ( (unsigned int)sub_10002598(a1: v14, a2: v15, a3: v13, a4: v14, a5: v16, a6: v17) != 0 )
    return nullptr;
  v20 = v18;
  do
    v21 = *v20++;
  while ( v21 != 0 );
  v182 = (unsigned int)(v20 - v18) - 1;
  v22 = 2LL * (unsigned int)(v182 + 5);
  v181 = v22;
  v23 = MEMORY[0x7FFE026C] == 10
      ? sub_10003A86(a1: v18, a2: v22, a3: &v180, a4: -1, a5: 0, a6: &v181)
      : sub_10003A91(a1: v18, a2: v22, a3: &v180, a4: -1, a5: 0, a6: &v181);
  if ( v23 < 0 )
    return nullptr;
  v25 = (__int64)v180;
  v26 = v181;
  v27 = v180;
  memset(v180, 0, v181);
  sub_10000D94(a1: (__int64)v27 + v26, a2: v24, a3: v175, a4: v25);
  sub_10000DCC(a1: v28, a2: v29, a3: a4, a4: v30);
  v186[1] = v33;
  v186[0] = v33 - 2;
  v187 = v34;
  v189 = 48;
  v192 = 64;
  memset(v184, 0, sizeof(v184));
  v191 = v186;
  v190 = 0;
  v193 = 0;
  v194 = 0;
  v35 = 85;
  if ( MEMORY[0x7FFE026C] != 10 )
    v35 = 82;
  v36 = sub_10000E80(a1: 0, a2: 16, a3: 0, a4: v35, a5: v31, a6: v32, a7: v154, a8: v157, a9: v160, a10: v163);
  if ( ((int (__fastcall *)(__int64, __int64, __int64, __int64 *, int *, _QWORD *))v36)(
         a1: v37,
         a2: v38,
         a3: 1179785,
         a4: &v178,
         a5: &v189,
         a6: v184) < 0 )
    return nullptr;
  if ( MEMORY[0x7FFE026C] == 10 )
    sub_10003A9C(a1: v39, a2: 0x8000, a3: &v180, a4: -1, a5: &v181, a6: 0x8000);
  else
    sub_10003AA7(a1: v39, a2: 0x8000, a3: &v180, a4: -1, a5: &v181, a6: 0x8000);
  v171 = 613;
  v169 = nullptr;
  memset(v184, 0, sizeof(v184));
  v41 = MEMORY[0x7FFE026C] == 10
      ? sub_10003A86(a1: &v185, a2: v40, a3: &v169, a4: -1, a5: 0, a6: &v171)
      : sub_10003A91(a1: &v185, a2: v40, a3: &v169, a4: -1, a5: 0, a6: &v171);
  if ( v41 < 0 )
    return nullptr;
  v44 = v169;
  v45 = v171;
  v46 = (int)v169;
  LOBYTE(v43) = 1;
  memset(v169, 0, v171);
  v177 = v44;
  if ( (unsigned int)sub_10002760(
                       a1: v46 + v45,
                       a2: v42,
                       a3: (_DWORD)v44,
                       a4: v178,
                       a5: 613,
                       a6: v43,
                       a7: v155,
                       a8: v158,
                       a9: v161) == 0 )
  {
    sub_10001380(a1: v48, a2: v49, a3: v47, a4: v178, a5: v50, a6: v51);
    return nullptr;
  }
  v52 = *((unsigned int *)v177 + 15);
  v168 = nullptr;
  v170 = v52;
  v172 = 2 * v52;
  if ( MEMORY[0x7FFE026C] == 10 )
    v53 = sub_10003A86(a1: v48, a2: v49, a3: &v168, a4: -1, a5: 0, a6: &v172);
  else
    v53 = sub_10003A91(a1: v48, a2: v49, a3: &v168, a4: -1, a5: 0, a6: &v172);
  if ( v53 < 0 )
    return nullptr;
  v55 = (unsigned __int16 *)v168;
  v56 = v170;
  v176 = (unsigned __int16 *)v168;
  memset(v168, 0, v172);
  v57 = v55;
  v58 = v56;
  if ( v56 != 0 )
  {
    v59 = v177 - (_BYTE *)v55;
    do
    {
      *(_BYTE *)v57 = *((_BYTE *)v57 + v59 + 94);
      v57 = (unsigned __int16 *)((char *)v57 + 1);
      --v58;
    }
    while ( v58 != 0 );
  }
  v60 = *((unsigned int *)v177 + 14);
  if ( (_DWORD)v60 != -1 )
  {
    if ( (v60 & 0x10) != 0 )
    {
      if ( (unsigned int)sub_10000D18(a1: v60, a2: v54, a3: (unsigned __int16 *)((char *)v175 + 983), a4: v55) == 0
        || (unsigned int)sub_10000D18(a1: v61, a2: v54, a3: (unsigned __int16 *)((char *)v175 + 987), a4: v176) == 0
        || (v62 & 4) != 0
        || (v62 & 2) != 0
        || (v62 & 0x4000) != 0 )
      {
        goto LABEL_44;
      }
      v165 = nullptr;
      v166 = 2LL * (v170 + (unsigned int)v182) + 8;
      if ( MEMORY[0x7FFE026C] == 10 )
        v63 = sub_10003A86(a1: v62, a2: v54, a3: &v165, a4: -1, a5: 0, a6: &v166);
      else
        v63 = sub_10003A91(a1: v62, a2: v54, a3: &v165, a4: -1, a5: 0, a6: &v166);
      if ( v63 < 0 )
        return nullptr;
      v65 = (__int64)v165;
      v66 = v166;
      v67 = v165;
      memset(v165, 0, v166);
      sub_10000D94(a1: (__int64)v67 + v66, a2: v64, a3: a4, a4: v65);
      sub_10000DCC(a1: v68, a2: v69, a3: (__int16 *)v176, a4: v70);
      sub_10000DCC(a1: v71, a2: v72, a3: (__int16 *)((char *)v175 + 993), a4: v73);
      sub_10002868(
        a1: v74,
        a2: v75,
        a3,
        a4: v76,
        a5,
        a6,
        a7: v156,
        a8: v159,
        a9: v162,
        a10: v164,
        a11: (__int64)&v179,
        a12: (__int64)&v167,
        a13: (__int64)&v174);
    }
    else
    {
      ++v167;
      if ( (v60 & 4) != 0 || (v60 & 2) != 0 || (v60 & 1) != 0 || (v60 & 0x100) != 0 || (v60 & 0x10000) != 0 )
        goto LABEL_44;
      v165 = nullptr;
      v166 = 2LL * (v56 + (unsigned int)v182);
      if ( MEMORY[0x7FFE026C] == 10 )
        v83 = sub_10003A86(a1: v60, a2: v54, a3: &v165, a4: -1, a5: 0, a6: &v166);
      else
        v83 = sub_10003A91(a1: v60, a2: v54, a3: &v165, a4: -1, a5: 0, a6: &v166);
      if ( v83 < 0 )
        return nullptr;
      v85 = (__int64)v165;
      v86 = v166;
      v87 = v165;
      memset(v165, 0, v166);
      sub_10000D94(a1: (__int64)v87 + v86, a2: v84, a3: a4, a4: v85);
      sub_10000DCC(a1: v88, a2: v89, a3: (__int16 *)v176, a4: v90);
      v173 = sub_100031EC(
               a1: v91,
               a2: v92,
               a3: a6,
               a4: v94,
               a5: (unsigned int)&v179,
               a6: v93,
               a7: v156,
               a8: v159,
               a9: v162,
               a10: v164);
    }
    if ( MEMORY[0x7FFE026C] == 10 )
      v79 = sub_10003A9C(a1: v77, a2: v78, a3: &v165, a4: -1, a5: &v166, a6: (unsigned int)v78);
    else
      v79 = sub_10003AA7(a1: v77, a2: v78, a3: &v165, a4: -1, a5: &v166, a6: (unsigned int)v78);
    if ( v79 < 0 )
      return nullptr;
  }
LABEL_44:
  if ( MEMORY[0x7FFE026C] == 10 )
    v80 = sub_10003A9C(a1: -1, a2: v54, a3: &v168, a4: -1, a5: &v172, a6: (unsigned int)v54);
  else
    v80 = sub_10003AA7(a1: -1, a2: v54, a3: &v168, a4: -1, a5: &v172, a6: (unsigned int)v54);
  if ( v80 < 0 )
    return nullptr;
  v95 = MEMORY[0x7FFE026C] == 10
      ? sub_10003A9C(a1: v81, a2: v82, a3: &v169, a4: v81, a5: &v171, a6: (unsigned int)v82)
      : sub_10003AA7(a1: v81, a2: v82, a3: &v169, a4: v81, a5: &v171, a6: (unsigned int)v82);
  if ( v95 < 0 )
    return nullptr;
  v169 = nullptr;
  v171 = 5021696;
  v98 = MEMORY[0x7FFE026C] == 10
      ? sub_10003A86(a1: v96, a2: v97, a3: &v169, a4: v96, a5: 0, a6: &v171)
      : sub_10003A91(a1: v96, a2: v97, a3: &v169, a4: v96, a5: 0, a6: &v171);
  if ( v98 < 0 )
    return nullptr;
  v100 = v169;
  v101 = v171;
  v185 = v169;
LABEL_67:
  memset(v100, 0, v101);
  if ( (unsigned int)sub_10002760(
                       a1: (int)v100 + (int)v101,
                       a2: v99,
                       a3: (_DWORD)v100,
                       a4: v178,
                       a5: 5021696,
                       a6: 0,
                       a7: v156,
                       a8: v159,
                       a9: v162) != 0 )
  {
    for ( i = 0; ; i = *(_DWORD *)v183 + (_DWORD)v177 )
    {
      LODWORD(v177) = i;
      v183 = &v185[i];
      v104 = *((unsigned int *)v183 + 15);
      v168 = nullptr;
      v170 = v104;
      v188 = v104;
      v172 = 2 * v104;
      if ( MEMORY[0x7FFE026C] == 10 )
        v105 = sub_10003A86(a1: v102, a2: v99, a3: &v168, a4: -1, a5: 0, a6: &v172);
      else
        v105 = sub_10003A91(a1: v102, a2: v99, a3: &v168, a4: -1, a5: 0, a6: &v172);
      if ( v105 < 0 )
        return nullptr;
      v107 = v168;
      v108 = v188;
      v109 = v183;
      memset(v168, 0, v172);
      v176 = (unsigned __int16 *)v107;
      for ( j = v107; v108 != 0; --v108 )
      {
        *(_BYTE *)j = *((_BYTE *)j + v109 - (char *)v107 + 94);
        j = (__int16 *)((char *)j + 1);
      }
      v111 = *((unsigned int *)v109 + 14);
      if ( (_DWORD)v111 != -1 )
      {
        if ( (v111 & 0x10) != 0 )
        {
          if ( (unsigned int)sub_10000D18(
                               a1: v111,
                               a2: v106,
                               a3: (unsigned __int16 *)((char *)v175 + 983),
                               a4: (unsigned __int16 *)v107) == 0
            || (unsigned int)sub_10000D18(a1: v111, a2: v106, a3: (unsigned __int16 *)((char *)v175 + 987), a4: v176) == 0
            || (v111 & 4) != 0
            || (v111 & 2) != 0
            || (v111 & 0x4000) != 0 )
          {
            goto LABEL_101;
          }
          v165 = nullptr;
          v166 = 2LL * (v170 + (unsigned int)v182) + 8;
          if ( MEMORY[0x7FFE026C] == 10 )
            v112 = sub_10003A86(a1: v111, a2: v106, a3: &v165, a4: -1, a5: 0, a6: &v166);
          else
            v112 = sub_10003A91(a1: v111, a2: v106, a3: &v165, a4: -1, a5: 0, a6: &v166);
          if ( v112 < 0 )
            return nullptr;
          v114 = (__int64)v165;
          v115 = v166;
          v116 = v165;
          memset(v165, 0, v166);
          sub_10000D94(a1: (__int64)v116 + v115, a2: v113, a3: a4, a4: v114);
          sub_10000DCC(a1: v117, a2: v118, a3: (__int16 *)v176, a4: v119);
          sub_10000DCC(a1: v120, a2: v121, a3: (__int16 *)((char *)v175 + 993), a4: v122);
          sub_10002868(
            a1: v123,
            a2: v124,
            a3,
            a4: v125,
            a5,
            a6,
            a7: v156,
            a8: v159,
            a9: v162,
            a10: v164,
            a11: (__int64)&v179,
            a12: (__int64)&v167,
            a13: (__int64)&v174);
        }
        else
        {
          ++v167;
          if ( (v111 & 4) != 0 || (v111 & 2) != 0 || (v111 & 1) != 0 || (v111 & 0x100) != 0 || (v111 & 0x10000) != 0 )
            goto LABEL_101;
          v165 = nullptr;
          v166 = 2LL * ((unsigned int)v182 + v170);
          if ( MEMORY[0x7FFE026C] == 10 )
            v128 = sub_10003A86(a1: v111, a2: v106, a3: &v165, a4: -1, a5: 0, a6: &v166);
          else
            v128 = sub_10003A91(a1: v111, a2: v106, a3: &v165, a4: -1, a5: 0, a6: &v166);
          if ( v128 < 0 )
            return nullptr;
          v130 = (__int64)v165;
          v131 = v166;
          v132 = v165;
          memset(v165, 0, v166);
          sub_10000D94(a1: (__int64)v132 + v131, a2: v129, a3: a4, a4: v130);
          sub_10000DCC(a1: v133, a2: v134, a3: (__int16 *)v176, a4: v135);
          v140 = sub_100031EC(
                   a1: v136,
                   a2: v137,
                   a3: a6,
                   a4: v139,
                   a5: (unsigned int)&v179,
                   a6: v138,
                   a7: v156,
                   a8: v159,
                   a9: v162,
                   a10: v164);
          v173 += v140;
        }
        if ( MEMORY[0x7FFE026C] == 10 )
          v141 = sub_10003A9C(a1: v126, a2: v127, a3: &v165, a4: -1, a5: &v166, a6: (unsigned int)v127);
        else
          v141 = sub_10003AA7(a1: v126, a2: v127, a3: &v165, a4: -1, a5: &v166, a6: (unsigned int)v127);
        if ( v141 < 0 )
          return nullptr;
      }
LABEL_101:
      if ( MEMORY[0x7FFE026C] == 10 )
        v142 = sub_10003A9C(a1: v111, a2: v106, a3: &v168, a4: -1, a5: &v172, a6: (unsigned int)v106);
      else
        v142 = sub_10003AA7(a1: v111, a2: v106, a3: &v168, a4: -1, a5: &v172, a6: (unsigned int)v106);
      if ( v142 < 0 )
        return nullptr;
      if ( *(_DWORD *)v183 == 0 )
      {
        v100 = v185;
        v101 = 5021696;
        goto LABEL_67;
      }
    }
  }
  if ( MEMORY[0x7FFE026C] == 10 )
    v143 = sub_10003A9C(a1: v102, a2: v99, a3: &v169, a4: -1, a5: &v171, a6: (unsigned int)v99);
  else
    v143 = sub_10003AA7(a1: v102, a2: v99, a3: &v169, a4: -1, a5: &v171, a6: (unsigned int)v99);
  if ( v143 < 0 )
    return nullptr;
  sub_10001380(a1: v145, a2: v146, a3: v144, a4: v178, a5: v147, a6: v148);
  if ( v173 != 0 )
  {
    sub_1000338C(a1: v173, a2: v149, a3: a5, (_DWORD)a4, a5: v150, a6: v151, a7: v156, a8: v159, a9: v162, a10: v164);
    v153 = v152 + v174;
  }
  else
  {
    v153 = v174;
  }
  *a11 += v179;
  *a12 += v167;
  *a13 += v153;
  return a13;
}

===== sub_019B0 =====
__int64 __fastcall sub_100019B0(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int16 *a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        __int64 a8)
{
  __int64 v9; // rbx
  int v10; // edx
  int v11; // edi
  int v12; // esi
  int v13; // r8d
  int v14; // r9d
  unsigned int (__fastcall *v15)(_QWORD, _QWORD, _QWORD, _QWORD, _QWORD, _QWORD); // r14
  int v16; // edx
  int v17; // edi
  int v18; // esi
  int v19; // r8d
  int v20; // r9d
  int v21; // edx
  int v22; // edi
  int v23; // esi
  int v24; // r8d
  int v25; // r9d
  int v26; // eax
  int v27; // edx
  int v28; // edi
  int v29; // r8d
  int v30; // r9d
  int v31; // edx
  int v32; // edi
  int v33; // esi
  int v34; // r8d
  int v35; // r9d
  int v36; // edx
  int v37; // edi
  int v38; // esi
  int v39; // r8d
  int v40; // r9d
  void (__fastcall *v41)(__int64, __int64, _QWORD); // r12
  __int64 v42; // rdi
  __int64 v43; // rsi
  __int64 v44; // rdi
  __int64 v45; // rsi
  __int64 v46; // rsi
  __int64 v47; // rbx
  int v48; // eax
  __int64 v49; // rsi
  int v50; // r8d
  int v51; // r9d
  _BYTE *v52; // r12
  __int64 v53; // rdi
  char v54; // al
  _BYTE *v55; // rdi
  __int64 v56; // rbx
  int v57; // eax
  __int64 v58; // rsi
  int v59; // r8d
  int v60; // r9d
  char *v61; // r15
  __int64 v62; // rdi
  char v63; // al
  _BYTE *v64; // rdi
  unsigned int (__fastcall *v65)(_QWORD, __int64, _QWORD, __int64 *, _QWORD, __int64); // r14
  __int64 v66; // rdi
  _BYTE *v67; // rcx
  __int64 v68; // rdi
  unsigned int (__fastcall *v69)(__int64, _QWORD, _QWORD, _QWORD, int *, _QWORD); // rsi
  unsigned int (__fastcall *v70)(__int64, _QWORD, __int64, _QWORD, char *, _QWORD); // rsi
  __int16 *v71; // rcx
  __int64 v72; // rsi
  __int16 v73; // ax
  __int64 v74; // rbx
  int v75; // eax
  __int64 v76; // rsi
  __int64 v77; // r11
  unsigned __int64 v78; // rcx
  __int16 *v79; // rdx
  void *v80; // rdi
  __int64 v81; // rdi
  __int64 v82; // rsi
  __int16 *v83; // r11
  int v84; // r8d
  int v85; // r9d
  __int16 v86; // si
  __int64 v87; // r11
  char v88; // cl
  _BYTE *v89; // rax
  __int64 v90; // rdi
  __int64 v91; // rsi
  int v92; // eax
  __int64 v93; // rsi
  int v94; // r8d
  int v95; // r9d
  char v96; // cl
  _BYTE *v97; // rax
  __int64 v98; // rdi
  __int64 v99; // rsi
  __int64 v100; // rdx
  __int64 v101; // rdi
  unsigned __int64 v102; // rsi
  int v103; // r8d
  int v104; // r9d
  char v106; // cl
  _BYTE *v107; // rax
  __int64 v108; // rdi
  __int64 v109; // rsi
  int v110; // eax
  __int64 v111; // rdx
  __int64 v112; // rdi
  __int64 v113; // rsi
  int v114; // r8d
  int v115; // r9d
  int v116; // eax
  int v117; // r8d
  int v118; // r9d
  void *v119; // rbx
  __int64 v120; // rdi
  char v121; // cl
  _BYTE *v122; // rdi
  __int64 v123; // rsi
  int v124; // eax
  __int64 v125; // rsi
  __int64 v126; // rsi
  void (__fastcall *v127)(_QWORD, __int64, _QWORD, _QWORD, __int64, _QWORD); // rdi
  __int64 v128; // rsi
  __int64 v129; // rsi
  int v130; // r8d
  int v131; // r9d
  char v132; // cl
  _BYTE *v133; // rax
  __int64 v134; // rsi
  int v135; // eax
  __int64 v136; // rsi
  char *v137; // r14
  char *v138; // rdx
  signed __int64 v139; // r12
  __int64 i; // rcx
  _BYTE *v141; // rcx
  __int64 j; // rdx
  char v143; // al
  __int64 v144; // rdi
  __int64 v145; // rsi
  int v146; // r8d
  int v147; // r9d
  char v148; // cl
  _BYTE *v149; // rax
  __int64 v150; // rsi
  __int64 v151; // rdi
  __int64 v152; // rsi
  int v153; // eax
  __int64 v154; // rsi
  int v155; // r8d
  int v156; // r9d
  char v157; // cl
  _BYTE *v158; // rax
  __int64 v159; // rsi
  __int64 v160; // rdi
  __int64 v161; // rsi
  int v162; // eax
  int v163; // eax
  int v164; // eax
  __int64 v165; // rsi
  __int64 v166; // rdx
  __int64 v167; // rdi
  __int64 v168; // rsi
  int v169; // r8d
  int v170; // r9d
  __int64 v171; // rdi
  __int64 v172; // rsi
  __int64 v173; // rsi
  int v174; // eax
  __int64 v175; // rdi
  __int64 v176; // rsi
  int v177; // eax
  __int16 *v178; // rcx
  __int16 v179; // ax
  int v180; // eax
  __int64 v181; // rsi
  __int64 v182; // r11
  unsigned __int64 v183; // rcx
  void *v184; // rdi
  __int64 v185; // rdi
  __int64 v186; // rsi
  __int16 *v187; // r11
  __int64 v188; // rdi
  __int64 v189; // rsi
  __int16 *v190; // r11
  int v191; // edi
  int v192; // esi
  int v193; // r8d
  int v194; // r9d
  int v195; // r11d
  __int64 v196; // rdi
  __int64 v197; // rsi
  int v198; // eax
  __int64 v199; // [rsp+0h] [rbp-100h]
  __int64 v200; // [rsp+0h] [rbp-100h]
  __int64 v201; // [rsp+0h] [rbp-100h]
  __int64 v202; // [rsp+0h] [rbp-100h]
  __int64 v203; // [rsp+8h] [rbp-F8h]
  __int64 v204; // [rsp+8h] [rbp-F8h]
  __int64 v205; // [rsp+8h] [rbp-F8h]
  __int64 v206; // [rsp+8h] [rbp-F8h]
  _BYTE *v207; // [rsp+10h] [rbp-F0h]
  _BYTE *v208; // [rsp+10h] [rbp-F0h]
  _BYTE *v209; // [rsp+10h] [rbp-F0h]
  _BYTE *v210; // [rsp+10h] [rbp-F0h]
  __int64 v211; // [rsp+18h] [rbp-E8h]
  __int64 v212; // [rsp+18h] [rbp-E8h]
  __int64 v213; // [rsp+18h] [rbp-E8h]
  __int64 v214; // [rsp+18h] [rbp-E8h]
  __int64 v215; // [rsp+68h] [rbp-98h] BYREF
  unsigned __int64 v216; // [rsp+70h] [rbp-90h] BYREF
  __int64 v217; // [rsp+78h] [rbp-88h] BYREF
  unsigned __int64 v218; // [rsp+80h] [rbp-80h] BYREF
  unsigned __int64 v219; // [rsp+88h] [rbp-78h] BYREF
  void *v220; // [rsp+90h] [rbp-70h] BYREF
  unsigned __int64 v221; // [rsp+98h] [rbp-68h] BYREF
  unsigned __int64 v222; // [rsp+A0h] [rbp-60h] BYREF
  unsigned __int64 v223; // [rsp+A8h] [rbp-58h] BYREF
  _BYTE *v224; // [rsp+B0h] [rbp-50h] BYREF
  _QWORD v225[2]; // [rsp+B8h] [rbp-48h] BYREF
  unsigned __int64 v226; // [rsp+C8h] [rbp-38h] BYREF
  char *v227; // [rsp+D0h] [rbp-30h] BYREF
  char *v228; // [rsp+D8h] [rbp-28h] BYREF
  void *v229; // [rsp+E0h] [rbp-20h] BYREF
  int v230; // [rsp+E8h] [rbp-18h]
  void *v231; // [rsp+F0h] [rbp-10h] BYREF
  void *v232; // [rsp+F8h] [rbp-8h] BYREF
  __int64 v233; // [rsp+100h] [rbp+0h] BYREF
  __int64 v234; // [rsp+108h] [rbp+8h] BYREF
  __int16 *v235; // [rsp+110h] [rbp+10h]
  __int64 v236; // [rsp+118h] [rbp+18h]
  int v237; // [rsp+120h] [rbp+20h] BYREF
  void (__fastcall *v238)(__int64, __int64, _QWORD); // [rsp+128h] [rbp+28h]
  void (*v239)(void); // [rsp+130h] [rbp+30h]
  unsigned int (__fastcall *v240)(_QWORD, __int64, _QWORD, _QWORD, __int64, _QWORD); // [rsp+138h] [rbp+38h]
  unsigned int (__fastcall *v241)(_QWORD, __int64, char *, __int64, __int64, _QWORD); // [rsp+140h] [rbp+40h]
  _WORD v242[4]; // [rsp+148h] [rbp+48h] BYREF
  __int64 v243; // [rsp+150h] [rbp+50h]
  _QWORD v244[2]; // [rsp+158h] [rbp+58h] BYREF
  _QWORD v245[2]; // [rsp+168h] [rbp+68h] BYREF
  _DWORD v246[3]; // [rsp+178h] [rbp+78h] BYREF
  _BYTE v247[20]; // [rsp+184h] [rbp+84h] BYREF
  unsigned int (__fastcall *v248[2])(_QWORD, _QWORD, _QWORD, _QWORD, _QWORD, _QWORD); // [rsp+198h] [rbp+98h] BYREF
  int v249; // [rsp+1A8h] [rbp+A8h] BYREF
  __int64 v250; // [rsp+1B0h] [rbp+B0h]
  _WORD *v251; // [rsp+1B8h] [rbp+B8h]
  int v252; // [rsp+1C0h] [rbp+C0h]
  __int64 v253; // [rsp+1C8h] [rbp+C8h]
  __int64 v254; // [rsp+1D0h] [rbp+D0h]
  int v255; // [rsp+1D8h] [rbp+D8h] BYREF
  __int64 v256; // [rsp+1E0h] [rbp+E0h]
  _WORD *v257; // [rsp+1E8h] [rbp+E8h]
  int v258; // [rsp+1F0h] [rbp+F0h]
  __int64 v259; // [rsp+1F8h] [rbp+F8h]
  __int64 v260; // [rsp+200h] [rbp+100h]
  char v261[8]; // [rsp+208h] [rbp+108h] BYREF
  __int64 v262; // [rsp+210h] [rbp+110h]
  unsigned int v264; // [rsp+270h] [rbp+170h]

  v245[1] = 0;
  v244[1] = 0;
  v225[1] = 0;
  v234 = 0;
  v233 = 0;
  v236 = 0;
  v217 = 0;
  v237 = 1;
  v215 = 0;
  v264 = 0;
  v245[0] = 0;
  v244[0] = 0;
  v225[0] = 0;
  v224 = nullptr;
  v228 = nullptr;
  v231 = nullptr;
  v227 = nullptr;
  v229 = nullptr;
  v232 = nullptr;
  v220 = nullptr;
  LODWORD(a8) = 32;
  v9 = sub_1000B223(a1: 0);
  v235 = (__int16 *)v9;
  v15 = (unsigned int (__fastcall *)(_QWORD, _QWORD, _QWORD, _QWORD, _QWORD, _QWORD))sub_10000008(
                                                                                       a1: v11,
                                                                                       a2: v12,
                                                                                       a3: v10,
                                                                                       a4: 1108548421,
                                                                                       a5: v13,
                                                                                       a6: v14);
  v248[0] = v15;
  v241 = (unsigned int (__fastcall *)(_QWORD, __int64, char *, __int64, __int64, _QWORD))sub_10000008(
                                                                                           a1: v17,
                                                                                           a2: v18,
                                                                                           a3: v16,
                                                                                           a4: 620740696,
                                                                                           a5: v19,
                                                                                           a6: v20);
  v26 = sub_10000008(a1: v22, a2: v23, a3: v21, a4: -808338015, a5: v24, a6: v25);
  v240 = (unsigned int (__fastcall *)(_QWORD, __int64, _QWORD, _QWORD, __int64, _QWORD))sub_10000008(
                                                                                          a1: v28,
                                                                                          a2: v26,
                                                                                          a3: v27,
                                                                                          a4: 249022034,
                                                                                          a5: v29,
                                                                                          a6: v30);
  v239 = (void (*)(void))sub_10000008(a1: v32, a2: v33, a3: v31, a4: 244689987, a5: v34, a6: v35);
  v41 = (void (__fastcall *)(_QWORD, _QWORD, _QWORD))sub_10000008(
                                                       a1: v37,
                                                       a2: v38,
                                                       a3: v36,
                                                       a4: 657708152,
                                                       a5: v39,
                                                       a6: v40);
  v238 = v41;
  if ( v15(a1: v42, a2: v43, a3: 0, a4: &v234, a5: 0, a6: 24) == 0
    && v15(a1: v44, a2: v45, a3: 0, a4: &v234, a5: v9 + 173, a6: 24) == 0 )
  {
    v46 = a8;
    goto LABEL_110;
  }
  v47 = 16;
  v222 = 16;
  if ( MEMORY[0x7FFE026C] == 10 )
    v48 = sub_10003A86(a1: v44, a2: v45, a3: &v224, a4: -1, a5: 0, a6: &v222);
  else
    v48 = sub_10003A91(a1: v44, a2: v45, a3: &v224, a4: -1, a5: 0, a6: &v222);
  if ( v48 < 0 )
    return 0;
  v52 = v224;
  memset(v224, 0, v222);
  v53 = (__int64)v52;
  do
  {
    v54 = sub_100015B0(
            a1: v53,
            a2: v49,
            a3: 10,
            a4: 250,
            a5: v50,
            a6: v51,
            a7: v199,
            a8: v203,
            a9: (__int64)v207,
            a10: v211);
    *v55 = v54 + 3;
    v53 = (__int64)(v55 + 1);
    --v47;
  }
  while ( v47 != 0 );
  v56 = 16;
  v226 = 16;
  v57 = MEMORY[0x7FFE026C] == 10
      ? sub_10003A86(a1: v53, a2: v49, a3: &v228, a4: -1, a5: 0, a6: &v226)
      : sub_10003A91(a1: v53, a2: v49, a3: &v228, a4: -1, a5: 0, a6: &v226);
  if ( v57 < 0 )
    return 0;
  v61 = v228;
  memset(v228, 0, v226);
  v62 = (__int64)v61;
  do
  {
    v63 = sub_100015B0(
            a1: v62,
            a2: v58,
            a3: 10,
            a4: 250,
            a5: v59,
            a6: v60,
            a7: v199,
            a8: v203,
            a9: (__int64)v207,
            a10: v211);
    *v64 = v63 + 3;
    v62 = (__int64)(v64 + 1);
    --v56;
  }
  while ( v56 != 0 );
  v65 = (unsigned int (__fastcall *)(_QWORD, __int64, _QWORD, __int64 *, _QWORD, __int64))v248[0];
  v66 = 16;
  v246[0] = 520;
  v246[1] = 26126;
  v246[2] = 16;
  v67 = v247;
  do
  {
    *v67 = v67[v52 - v247];
    ++v67;
    --v66;
  }
  while ( v66 != 0 );
  if ( v241(a1: 0, a2: v58, a3: (char *)v246, a4: v234, a5: 28, a6: 0) != 0
    && v69(a1: v68, a2: v69, a3: (unsigned int)(v68 + 4), a4: 0, a5: &v237, a6: 0) != 0
    && v70(a1: v68, a2: v70, a3: 1, a4: 0, a5: v61, a6: 0) != 0 )
  {
    v71 = a4;
    v72 = (unsigned int)(v68 + 2);
    do
    {
      v73 = *v71;
      v71 = (__int16 *)((char *)v71 + v72);
    }
    while ( v73 != 0 );
    v74 = 2 * (v71 - a4) + 8;
    v218 = v74;
    if ( MEMORY[0x7FFE026C] == 10 )
      v75 = sub_10003A86(a1: v68, a2: v72, a3: &v220, a4: -1, a5: 0, a6: &v218);
    else
      v75 = sub_10003A91(a1: v68, a2: v72, a3: &v220, a4: -1, a5: 0, a6: &v218);
    if ( v75 < 0 )
      return 0;
    v77 = (__int64)v220;
    v78 = v218;
    v79 = v235;
    v80 = v220;
    memset(v220, 0, v218);
    sub_10000D94(a1: (__int64)v80 + v78, a2: v76, a3: v79, a4: v77);
    sub_10000DCC(a1: v81, a2: v82, a3: a4, a4: v83);
    v242[1] = v74;
    v242[0] = v74 - v86;
    v243 = v87;
    v255 = 48;
    v256 = 0;
    v258 = 64;
    v259 = 0;
    memset(v245, 0, sizeof(v245));
    v260 = 0;
    v257 = v242;
    v88 = 85;
    if ( MEMORY[0x7FFE026C] != 10 )
      v88 = 82;
    v89 = sub_10000E80(
            a1: (__int64)v246,
            a2: 16,
            a3: 0,
            a4: v88,
            a5: v84,
            a6: v85,
            a7: v199,
            a8: v203,
            a9: v207,
            a10: v211);
    v92 = ((__int64 (__fastcall *)(__int64, __int64, __int64, __int64 *, int *, _QWORD *))v89)(
            a1: v90,
            a2: v91,
            a3: 1179785,
            a4: &v217,
            a5: &v255,
            a6: v245);
    if ( v217 == -1 || v92 < 0 )
      return 0;
    v96 = 17;
    if ( MEMORY[0x7FFE026C] != 10 )
      v96 = 14;
    v97 = sub_10000E80(a1: v217, a2: v93, a3: 0, a4: v96, a5: v94, a6: v95, a7: v200, a8: v204, a9: v208, a10: v212);
    if ( ((int (__fastcall *)(__int64, __int64, _QWORD, __int64, char *, __int64))v97)(
           a1: v98,
           a2: v99,
           a3: v248,
           a4: v98,
           a5: v261,
           a6: 24) < 0 )
    {
      sub_10001380(a1: v101, a2: v102, a3: v100, a4: v217, a5: v103, a6: v104);
      return 0;
    }
    memset(v244, 0, v102);
    v251 = v242;
    v249 = 48;
    v250 = 0;
    v252 = 64;
    v253 = 0;
    v254 = 0;
    v106 = 85;
    if ( MEMORY[0x7FFE026C] != 10 )
      v106 = 82;
    v107 = sub_10000E80(a1: 0, a2: v102, a3: 0, a4: v106, a5: v103, a6: v104, a7: v201, a8: v205, a9: v209, a10: v213);
    v110 = ((__int64 (__fastcall *)(__int64, __int64, __int64, __int64 *, int *, _QWORD *))v107)(
             a1: v108,
             a2: v109,
             a3: 1179926,
             a4: &v215,
             a5: &v249,
             a6: v244);
    if ( v215 == -1 || v110 < 0 )
    {
      v165 = a8;
LABEL_97:
      sub_10001380(a1: v112, a2: v165, a3: v111, a4: v217, a5: v114, a6: v115);
      sub_10001380(a1: v167, a2: v168, a3: v166, a4: v215, a5: v169, a6: v170);
      if ( MEMORY[0x7FFE026C] == 10 )
        sub_10003A9C(a1: v171, a2: v172, a3: &v220, a4: -1, a5: &v218, a6: 0x8000);
      else
        sub_10003AA7(a1: v171, a2: v172, a3: &v220, a4: -1, a5: &v218, a6: 0x8000);
      goto LABEL_101;
    }
    v223 = 0x100000;
    if ( MEMORY[0x7FFE026C] == 10 )
      v116 = sub_10003A86(a1: v112, a2: v113, a3: &v231, a4: -1, a5: 0, a6: &v223);
    else
      v116 = sub_10003A91(a1: v112, a2: v113, a3: &v231, a4: -1, a5: 0, a6: &v223);
    if ( v116 < 0 )
      return 0;
    v119 = v231;
    memset(v231, 0, v223);
    v120 = 0;
    if ( v119 == nullptr )
    {
      v126 = a8;
      goto LABEL_91;
    }
    memset(v225, 0, sizeof(v225));
    v121 = 6;
    if ( MEMORY[0x7FFE026C] != 10 )
      v121 = 3;
    v122 = sub_10000E80(
             a1: (__int64)&v226,
             a2: 0,
             a3: 0,
             a4: v121,
             a5: v117,
             a6: v118,
             a7: v199,
             a8: v203,
             a9: v207,
             a10: v211);
    if ( (unsigned __int64)(v262 - v123) >= 0x100000 )
      JUMPOUT(0x20001F82);
    v124 = ((__int64 (__fastcall *)(_BYTE *, __int64, _QWORD, __int64, _QWORD, _QWORD))v122)(
             a1: v122,
             a2: v123,
             a3: 0,
             a4: v217,
             a5: 0,
             a6: 0);
    v120 = 0;
    if ( v124 < 0 )
      return 0;
    v126 = LODWORD(v225[1]) + v125;
    v230 = v225[1];
    if ( LODWORD(v225[1]) == 0 )
    {
LABEL_91:
      if ( MEMORY[0x7FFE026C] == 10 )
        v164 = sub_10003A9C(a1: v120, a2: v126, a3: &v231, a4: -1, a5: &v223, a6: 0x8000);
      else
        v164 = sub_10003AA7(a1: v120, a2: v126, a3: &v231, a4: -1, a5: &v223, a6: 0x8000);
      if ( v164 < 0 )
        return 0;
      goto LABEL_97;
    }
    if ( LODWORD(v225[1]) >= 0x100000 )
      JUMPOUT(0x20001FDD);
    v264 = 1;
    if ( v240(a1: v240, a2: v126, a3: 0, a4: 0, a5: 1, a6: 0) != 0 )
    {
      v127(a1: v127, a2: v128, a3: 0, a4: 0, a5: 1, a6: 0);
      memset(v225, 0, sizeof(v225));
      v132 = 8;
      if ( MEMORY[0x7FFE026C] != 10 )
        v132 = 5;
      v133 = sub_10000E80(
               a1: (__int64)&v226,
               a2: v129,
               a3: 0,
               a4: v132,
               a5: v130,
               a6: v131,
               a7: v199,
               a8: v203,
               a9: v207,
               a10: v211);
      if ( ((int (__fastcall *)(_BYTE *, __int64, _QWORD, __int64, _QWORD, _QWORD))v133)(
             a1: v133,
             a2: v134,
             a3: 0,
             a4: v215,
             a5: 0,
             a6: 0) < 0 )
        return 0;
      memset(v119, 0, 0x100000u);
    }
    if ( v65(a1: 0, a2: v128, a3: 0, a4: &v233, a5: 0, a6: 24) != 0
      || v65(a1: v120, a2: v126, a3: 0, a4: &v233, a5: (char *)v235 + 173, a6: 24) != 0 )
    {
      v221 = 256;
      v135 = MEMORY[0x7FFE026C] == 10
           ? sub_10003A86(a1: v120, a2: v126, a3: &v227, a4: -1, a5: 0, a6: &v221)
           : sub_10003A91(a1: v120, a2: v126, a3: &v227, a4: -1, a5: 0, a6: &v221);
      if ( v135 < 0 )
        return 0;
      v137 = v227;
      v138 = v227;
      v139 = v52 - v227;
      memset(v227, 0, v221);
      for ( i = 16; i != 0; --i )
      {
        *v138 = v138[v139];
        ++v138;
      }
      v141 = v137 + 16;
      for ( j = 16; j != 0; --j )
      {
        v143 = *v61++;
        *v141++ = v143;
      }
      if ( v241(a1: 0, a2: v136, a3: (char *)v235 + 281, a4: v233, a5: 276, a6: 0) != 0
        && v240(a1: v144, a2: v145, a3: 0, a4: v236, a5: (unsigned int)(v144 + 1), a6: 0) != 0 )
      {
        memset(v225, 0, sizeof(v225));
        v148 = 8;
        if ( MEMORY[0x7FFE026C] != 10 )
          v148 = 5;
        v149 = sub_10000E80(
                 a1: (__int64)&v226,
                 a2: v145,
                 a3: 0,
                 a4: v148,
                 a5: v146,
                 a6: v147,
                 a7: v199,
                 a8: v203,
                 a9: v207,
                 a10: v211);
        if ( ((int (__fastcall *)(_BYTE *, __int64, _QWORD, __int64, _QWORD, _QWORD))v149)(
               a1: v149,
               a2: v150,
               a3: 0,
               a4: v215,
               a5: 0,
               a6: 0) < 0 )
          return 0;
        v219 = 224;
        v153 = MEMORY[0x7FFE026C] == 10
             ? sub_10003A86(a1: v151, a2: v152, a3: &v229, a4: -1, a5: 0, a6: &v219)
             : sub_10003A91(a1: v151, a2: v152, a3: &v229, a4: -1, a5: 0, a6: &v219);
        if ( v153 < 0 )
          return 0;
        memset(v229, 0, v219);
        memset(v225, 0, sizeof(v225));
        v157 = 8;
        if ( MEMORY[0x7FFE026C] != 10 )
          v157 = 5;
        v158 = sub_10000E80(
                 a1: (__int64)&v226,
                 a2: v154,
                 a3: 0,
                 a4: v157,
                 a5: v155,
                 a6: v156,
                 a7: v202,
                 a8: v206,
                 a9: v210,
                 a10: v214);
        if ( ((int (__fastcall *)(_BYTE *, __int64, _QWORD, __int64, _QWORD, _QWORD))v158)(
               a1: v158,
               a2: v159,
               a3: 0,
               a4: v215,
               a5: 0,
               a6: 0) < 0 )
          return 0;
        v162 = MEMORY[0x7FFE026C] == 10
             ? sub_10003A9C(a1: v160, a2: v161, a3: &v229, a4: -1, a5: &v219, a6: 0x8000)
             : sub_10003AA7(a1: v160, a2: v161, a3: &v229, a4: -1, a5: &v219, a6: 0x8000);
        if ( v162 < 0 )
          return 0;
      }
      v163 = MEMORY[0x7FFE026C] == 10
           ? sub_10003A9C(a1: v144, a2: v145, a3: &v227, a4: -1, a5: &v221, a6: 0x8000)
           : sub_10003AA7(a1: v144, a2: v145, a3: &v227, a4: -1, a5: &v221, a6: 0x8000);
      if ( v163 < 0 )
        return 0;
    }
    if ( v236 != 0 )
      v239();
    if ( v233 != 0 )
      v238(a1: v120, a2: v126, a3: 0);
    goto LABEL_91;
  }
  v173 = a8;
LABEL_101:
  if ( MEMORY[0x7FFE026C] == 10 )
    v174 = sub_10003A9C(a1: v68, a2: v173, a3: &v224, a4: -1, a5: &v222, a6: 0x8000);
  else
    v174 = sub_10003AA7(a1: v68, a2: v173, a3: &v224, a4: -1, a5: &v222, a6: 0x8000);
  if ( v174 < 0 )
    return 0;
  v177 = MEMORY[0x7FFE026C] == 10
       ? sub_10003A9C(a1: v175, a2: v176, a3: &v228, a4: -1, a5: &v226, a6: 0x8000)
       : sub_10003AA7(a1: v175, a2: v176, a3: &v228, a4: -1, a5: &v226, a6: 0x8000);
  if ( v177 < 0 )
    return 0;
  v44 = v264;
  v9 = (__int64)v235;
  v41 = v238;
LABEL_110:
  if ( v234 != 0 )
    v41(a1: v44, a2: v46, a3: 0);
  if ( (_DWORD)v44 == 0 )
    return 0;
  v178 = a4;
  do
    v179 = *v178++;
  while ( v179 != 0 );
  v216 = 2LL * ((unsigned int)(v178 - a4) - 1) + 34;
  v180 = MEMORY[0x7FFE026C] == 10
       ? sub_10003A86(a1: v44, a2: v46, a3: &v232, a4: -1, a5: 0, a6: &v216)
       : sub_10003A91(a1: v44, a2: v46, a3: &v232, a4: -1, a5: 0, a6: &v216);
  if ( v180 < 0 )
    return 0;
  v182 = (__int64)v232;
  v183 = v216;
  v184 = v232;
  memset(v232, 0, v216);
  sub_10000D94(a1: (__int64)v184 + v183, a2: v181, a3: a4, a4: v182);
  sub_10000DCC(a1: v185, a2: v186, a3: (__int16 *)(v9 + 983), a4: v187);
  sub_10000DCC(a1: v188, a2: v189, a3: (__int16 *)(v9 + 91), a4: v190);
  sub_10001678(
    a1: v191,
    a2: v192,
    a3: v195,
    (_DWORD)a4,
    a5: v193,
    a6: v194,
    a7: v199,
    a8: v203,
    a9: (__int64)v207,
    a10: v211);
  if ( MEMORY[0x7FFE026C] == 10 )
    v198 = sub_10003A9C(a1: v196, a2: v197, a3: &v232, a4: -1, a5: &v216, a6: 0x8000);
  else
    v198 = sub_10003AA7(a1: v196, a2: v197, a3: &v232, a4: -1, a5: &v216, a6: 0x8000);
  if ( v198 >= 0 )
    JUMPOUT(0x2000258D);
  return 0;
}

===== sub_01678 =====
__int64 __fastcall sub_10001678(
        __int64 a1,
        __int64 a2,
        __int16 *a3,
        __int16 *a4,
        __int64 a5,
        __int64 a6,
        unsigned __int64 a7,
        __int64 a8,
        char *a9,
        unsigned __int64 a10)
{
  __int64 v10; // rbx
  __int64 v13; // rax
  __int16 *v14; // rdi
  __int16 v15; // cx
  __int64 v16; // rdi
  __int16 v17; // r12
  int v18; // eax
  __int64 v19; // rsi
  __int64 v21; // r11
  unsigned __int64 v22; // rcx
  __int16 *v23; // rdx
  void *v24; // rdi
  __int64 v25; // rdi
  __int64 v26; // rsi
  __int16 *v27; // r11
  __int64 v28; // rsi
  int v29; // r8d
  int v30; // r9d
  __int64 v31; // r11
  char v32; // cl
  _BYTE *v33; // rax
  __int64 v34; // rdi
  __int64 v35; // rsi
  __int64 v36; // rdi
  __int64 v37; // rsi
  __int16 *v38; // rcx
  __int16 v39; // ax
  __int64 v40; // r12
  int v41; // eax
  __int64 v42; // rsi
  __int16 *v43; // r15
  unsigned __int64 v44; // rcx
  __int16 *v45; // rdx
  __int16 *v46; // rdi
  __int64 v47; // rdi
  __int64 v48; // rsi
  __int64 v49; // rdi
  __int64 v50; // rsi
  unsigned __int16 v51; // r12
  __int64 v52; // r13
  int v53; // eax
  int v54; // r9d
  __int64 v55; // rsi
  _BYTE *v56; // rdx
  __int64 v57; // r15
  char v58; // cl
  _BYTE *v59; // rax
  __int64 v60; // rdi
  __int64 v61; // rsi
  __int64 v62; // rdx
  __int64 v63; // rdi
  __int64 v64; // rsi
  int v65; // r8d
  int v66; // r9d
  __int64 v67; // rsi
  __int64 v68; // rdi
  __int64 v69; // rsi
  __int64 v70; // rdi
  __int64 v71; // rsi
  __int64 v72; // [rsp+0h] [rbp-89h]
  __int64 v73; // [rsp+0h] [rbp-89h]
  __int64 v74; // [rsp+8h] [rbp-81h]
  __int64 v75; // [rsp+8h] [rbp-81h]
  _BYTE *v76; // [rsp+10h] [rbp-79h]
  _BYTE *v77; // [rsp+10h] [rbp-79h]
  __int64 v78; // [rsp+18h] [rbp-71h]
  __int64 v79; // [rsp+18h] [rbp-71h]
  unsigned __int64 v80; // [rsp+30h] [rbp-59h] BYREF
  __int16 *v81; // [rsp+38h] [rbp-51h] BYREF
  void *v82; // [rsp+40h] [rbp-49h] BYREF
  __int64 v83; // [rsp+48h] [rbp-41h] BYREF
  __int16 *v84; // [rsp+50h] [rbp-39h]
  _WORD v85[4]; // [rsp+58h] [rbp-31h] BYREF
  __int64 v86; // [rsp+60h] [rbp-29h]
  _BYTE v87[16]; // [rsp+68h] [rbp-21h] BYREF
  int v88; // [rsp+78h] [rbp-11h] BYREF
  __int64 v89; // [rsp+80h] [rbp-9h]
  _WORD *v90; // [rsp+88h] [rbp-1h]
  int v91; // [rsp+90h] [rbp+7h]
  __int64 v92; // [rsp+98h] [rbp+Fh]
  __int64 v93; // [rsp+A0h] [rbp+17h]

  a8 = v10;
  v83 = 0;
  a9 = nullptr;
  v82 = nullptr;
  v81 = nullptr;
  v13 = sub_1000B223(a1);
  v14 = a4;
  v84 = (__int16 *)v13;
  do
    v15 = *v14++;
  while ( v15 != 0 );
  v16 = v14 - a4;
  v17 = 2 * v16 + 8;
  v80 = 2 * v16 + 8;
  if ( MEMORY[0x7FFE026C] == 10 )
    v18 = sub_10003A86(a1: v16, a2: 4, a3: &v82, a4: -1, a5: 0, a6: &v80);
  else
    v18 = sub_10003A91(a1: v16, a2: 4, a3: &v82, a4: -1, a5: 0, a6: &v80);
  if ( v18 < 0 )
    return 0;
  v21 = (__int64)v82;
  v22 = v80;
  v23 = v84;
  v24 = v82;
  memset(v82, 0, v80);
  sub_10000D94(a1: (__int64)v24 + v22, a2: v19, a3: v23, a4: v21);
  sub_10000DCC(a1: v25, a2: v26, a3: a4, a4: v27);
  v85[1] = v17;
  v85[0] = v17 - 2;
  v86 = v31;
  v88 = 48;
  v91 = 64;
  memset(v87, 0, sizeof(v87));
  v90 = v85;
  v89 = 0;
  v92 = 0;
  v93 = 0;
  v32 = 51;
  if ( MEMORY[0x7FFE026C] != 10 )
    v32 = 48;
  v33 = sub_10000E80(a1: 0, a2: v28, a3: 0, a4: v32, a5: v29, a6: v30, a7: v72, a8: v74, a9: v76, a10: v78);
  if ( ((int (__fastcall *)(__int64, __int64, __int64, __int64 *, int *, _BYTE *))v33)(
         a1: v34,
         a2: v35,
         a3: 1114240,
         a4: &v83,
         a5: &v88,
         a6: v87) < 0 )
    return 0;
  v38 = a3;
  do
    v39 = *v38++;
  while ( v39 != 0 );
  v40 = 2 * (v38 - a3) + 8;
  a10 = v40;
  v41 = MEMORY[0x7FFE026C] == 10
      ? sub_10003A86(a1: v36, a2: v37, a3: &v81, a4: -1, a5: 0, a6: &a10)
      : sub_10003A91(a1: v36, a2: v37, a3: &v81, a4: -1, a5: 0, a6: &a10);
  if ( v41 < 0 )
    return 0;
  v43 = v81;
  v44 = a10;
  v45 = v84;
  v46 = v81;
  memset(v81, 0, a10);
  sub_10000D94(a1: (__int64)v46 + v44, a2: v42, a3: v45, a4: (__int64)v43);
  sub_10000DCC(a1: v47, a2: v48, a3, a4: v43);
  v51 = v40 - 2;
  v52 = v51;
  a7 = v51 + 24LL;
  v53 = MEMORY[0x7FFE026C] == 10
      ? sub_10003A86(a1: v49, a2: v50, a3: &a9, a4: -1, a5: 0, a6: &a7)
      : sub_10003A91(a1: v49, a2: v50, a3: &a9, a4: -1, a5: 0, a6: &a7);
  if ( v53 < 0 )
    return 0;
  v55 = (__int64)a9;
  v56 = a9 + 20;
  memset(a9, 0, a7);
  if ( v51 != 0 )
  {
    v57 = (char *)v43 - v56;
    do
    {
      *v56 = v56[v57];
      ++v56;
      --v52;
    }
    while ( v52 != 0 );
  }
  *(_BYTE *)v55 = 0;
  *(_QWORD *)(v55 + 8) = 0;
  *(_DWORD *)(v55 + 16) = v51;
  memset(v87, 0, sizeof(v87));
  v58 = 39;
  if ( MEMORY[0x7FFE026C] != 10 )
    v58 = 36;
  v59 = sub_10000E80(a1: (__int64)&v88, a2: v55, a3: 0, a4: v58, a5: 0, a6: v54, a7: v73, a8: v75, a9: v77, a10: v79);
  if ( ((int (__fastcall *)(__int64, __int64, _BYTE *, __int64, __int64, _QWORD))v59)(
         a1: v60,
         a2: v61,
         a3: v87,
         a4: v83,
         a5: v61,
         a6: (unsigned int)v51 + 24) < 0
    || (int)sub_10001380(a1: v63, a2: v64, a3: v62, a4: v83, a5: v65, a6: v66) < 0 )
  {
    return 0;
  }
  if ( MEMORY[0x7FFE026C] == 10 )
    sub_10003A9C(a1: 0x8000, a2: v67, a3: &a9, a4: -1, a5: &a7, a6: 0x8000);
  else
    sub_10003AA7(a1: 0x8000, a2: v67, a3: &a9, a4: -1, a5: &a7, a6: 0x8000);
  if ( MEMORY[0x7FFE026C] == 10 )
    sub_10003A9C(a1: v68, a2: v69, a3: &v81, a4: -1, a5: &a10, a6: (unsigned int)v68);
  else
    sub_10003AA7(a1: v68, a2: v69, a3: &v81, a4: -1, a5: &a10, a6: (unsigned int)v68);
  if ( MEMORY[0x7FFE026C] == 10 )
    sub_10003A9C(a1: v70, a2: v71, a3: &v82, a4: -1, a5: &v80, a6: (unsigned int)v70);
  else
    sub_10003AA7(a1: v70, a2: v71, a3: &v82, a4: -1, a5: &v80, a6: (unsigned int)v70);
  return 1;
}

===== sub_02598 =====
__int64 __fastcall sub_10002598(__int64 a1, _DWORD a2, _DWORD a3, unsigned __int16 *a4)
{
  __int64 v5; // rax
  __int64 v6; // rsi
  __int64 v7; // rdi
  __int64 v8; // rsi
  __int64 v10; // rdi
  __int64 v11; // rsi
  __int64 v12; // rdi
  __int64 v13; // rsi
  __int64 v14; // rdi
  __int64 v15; // rsi
  __int64 v16; // rdi
  __int64 v17; // rsi
  __int64 v18; // rdi
  __int64 v19; // rsi
  __int64 v20; // rdi
  __int64 v21; // rsi
  __int64 v22; // rdi
  __int64 v23; // rsi
  __int64 v24; // rdi
  __int64 v25; // rsi
  __int64 v26; // rdi
  __int64 v27; // rsi
  __int64 v28; // rdi
  __int64 v29; // rsi
  __int64 v30; // rdi
  __int64 v31; // rsi
  __int64 v32; // rdi
  __int64 v33; // rsi
  __int64 v34; // rdi
  __int64 v35; // rsi
  __int64 v36; // rdi
  __int64 v37; // rsi
  __int64 v38; // rdi
  __int64 v39; // rsi
  __int64 v40; // rdi
  __int64 v41; // rsi
  unsigned int v42; // r11d

  v5 = sub_1000B223(a1);
  if ( sub_10000CB8(a1: v5, a2: v6, a3: v5 + 557, a4) != nullptr
    || sub_10000CB8(a1: v7, a2: v8, a3: v7 + 603, a4) != nullptr
    || sub_10000CB8(a1: v10, a2: v11, a3: v10 + 619, a4) != nullptr
    || sub_10000CB8(a1: v12, a2: v13, a3: v12 + 649, a4) != nullptr
    || sub_10000CB8(a1: v14, a2: v15, a3: v14 + 675, a4) != nullptr
    || sub_10000CB8(a1: v16, a2: v17, a3: v16 + 707, a4) != nullptr
    || sub_10000CB8(a1: v18, a2: v19, a3: v18 + 735, a4) != nullptr
    || sub_10000CB8(a1: v20, a2: v21, a3: v20 + 759, a4) != nullptr
    || sub_10000CB8(a1: v22, a2: v23, a3: v22 + 775, a4) != nullptr
    || sub_10000CB8(a1: v24, a2: v25, a3: v24 + 791, a4) != nullptr
    || sub_10000CB8(a1: v26, a2: v27, a3: v26 + 801, a4) != nullptr
    || sub_10000CB8(a1: v28, a2: v29, a3: v28 + 813, a4) != nullptr
    || sub_10000CB8(a1: v30, a2: v31, a3: v30 + 831, a4) != nullptr
    || sub_10000CB8(a1: v32, a2: v33, a3: v32 + 849, a4) != nullptr
    || sub_10000CB8(a1: v34, a2: v35, a3: v34 + 877, a4) != nullptr
    || sub_10000CB8(a1: v36, a2: v37, a3: v36 + 901, a4) != nullptr
    || sub_10000CB8(a1: v38, a2: v39, a3: v38 + 919, a4) != nullptr )
  {
    return 1;
  }
  LOBYTE(v42) = sub_10000CB8(a1: v40, a2: v41, a3: v40 + 971, a4) != nullptr;
  return v42;
}

===== sub_02760 =====
__int64 __fastcall sub_10002760(__int64 a1, __int64 a2, __int64 a3, __int64 a4, int a5, char a6)
{
  char v7; // cl
  _BYTE *v8; // rax
  unsigned int v9; // ebx
  __int64 v10; // rdi
  __int64 v11; // rsi
  __int64 v12; // rsi
  int v13; // r8d
  char v14; // r9
  char v16; // cl
  _BYTE *v17; // rax
  __int64 v18; // rdi
  __int64 v19; // rsi
  int v20; // eax
  __int64 v21; // rdi
  __int64 v22; // rsi
  int v23; // r8d
  char v24; // r9
  char v25; // cl
  _BYTE *v26; // rax
  __int64 v27; // rdx
  __int64 v28; // rdi
  __int64 v29; // rsi
  __int64 v30; // [rsp+0h] [rbp-98h]
  __int64 v31; // [rsp+0h] [rbp-98h]
  __int64 v32; // [rsp+0h] [rbp-98h]
  __int64 v33; // [rsp+8h] [rbp-90h]
  __int64 v34; // [rsp+8h] [rbp-90h]
  __int64 v35; // [rsp+8h] [rbp-90h]
  _BYTE *v36; // [rsp+10h] [rbp-88h]
  _BYTE *v37; // [rsp+10h] [rbp-88h]
  _BYTE *v38; // [rsp+10h] [rbp-88h]
  __int64 v39; // [rsp+18h] [rbp-80h]
  __int64 v40; // [rsp+18h] [rbp-80h]
  __int64 v41; // [rsp+18h] [rbp-80h]
  _QWORD v42[3]; // [rsp+60h] [rbp-38h] BYREF
  __int64 v43; // [rsp+78h] [rbp-20h] BYREF

  LOBYTE(a2) = a6;
  v7 = 72;
  if ( MEMORY[0x7FFE026C] != 10 )
    v7 = 69;
  v8 = sub_10000E80(a1, a2, a3: 0, a4: v7, a5, a6, a7: v30, a8: v33, a9: v36, a10: v39);
  v9 = 0;
  if ( ((int (__fastcall *)(__int64, __int64, __int64, _QWORD *, _QWORD, _QWORD))v8)(
         a1: v10,
         a2: v11,
         a3: 0x10000000,
         a4: v42,
         a5: 0,
         a6: 0) < 0 )
    return 0;
  memset(&v42[1], 0, 0x10u);
  v16 = 53;
  if ( MEMORY[0x7FFE026C] != 10 )
    v16 = 50;
  v17 = sub_10000E80(a1: (__int64)&v43, a2: v12, a3: 0, a4: v16, a5: v13, a6: v14, a7: v31, a8: v34, a9: v37, a10: v40);
  v20 = ((__int64 (__fastcall *)(__int64, __int64, _QWORD, __int64, _QWORD, _QWORD))v17)(
          a1: v18,
          a2: v19,
          a3: v42[0],
          a4,
          a5: 0,
          a6: 0);
  if ( v20 == 259 )
  {
    v25 = 4;
    if ( MEMORY[0x7FFE026C] != 10 )
      v25 = 1;
    v26 = sub_10000E80(a1: v21, a2: v22, a3: 0, a4: v25, a5: v23, a6: v24, a7: v32, a8: v35, a9: v38, a10: v41);
    LOBYTE(v27) = 1;
    v20 = ((__int64 (__fastcall *)(__int64, __int64, __int64, _QWORD, _QWORD))v26)(
            a1: v28,
            a2: v29,
            a3: v27,
            a4: v42[0],
            a5: 0);
  }
  LOBYTE(v9) = v20 >= 0;
  return v9;
}