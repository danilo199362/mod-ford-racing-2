// Keep legacy six-entry menu tables in bounds. The extra packs use
// their English slot plus a separate extended ID in the shared data page.
static int language97(BYTE *addon,int expanded){
 static const struct {DWORD id; BYTE native; const char *suffix; const wchar_t *text[12];} languages[]={
  {5,7,"cz",{L"TRAŤ",L"NORMÁLNÍ",L"OPAČNĚ",L"VELMI TĚŽKÁ",L"ČEKÁNÍ NA JEZDCE",L"HOSTITEL VOLÍ ZÁVOD",L"TURBO",L"PŘEDJÍŽDĚNÍ",L"ŠTAFETA",L"V KAŽDÉM KOLE MÁŠ DVĚ ZRYCHLENÍ. VYUŽIJ JE CHYTŘE A ZVÍTĚZÍŠ!",L"PŘEDJEĎ CO NEJVÍCE SOUPEŘŮ, NEŽ VYPRŠÍ ČAS.",L"DOPRAV ŠTAFETU TŘIKRÁT KOLEM TRATI. JAK RYCHLE JI PŘEDÁŠ?"}},
  {21,9,"po",{L"TOR",L"NORMALNIE",L"ODWROTNIE",L"BARDZO TRUDNY",L"CZEKANIE NA GRACZY",L"HOST USTAWIA WYŚCIG",L"TURBO",L"WYPRZEDZANIE",L"SZTAFETA",L"MASZ DWA DOPALACZE NA OKRĄŻENIE. WYKORZYSTAJ JE DOBRZE, ABY WYGRAĆ!",L"WYPRZEDŹ JAK NAJWIĘCEJ AUT, ZANIM SKOŃCZY SIĘ CZAS.",L"POKONAJ Z PAŁECZKĄ TRZY OKRĄŻENIA. JAK SZYBKO JĄ PRZEKAŻESZ?"}},
  {25,8,"ru",{L"ТРАССА",L"ОБЫЧНОЕ",L"ОБРАТНОЕ",L"ОЧЕНЬ СЛОЖНО",L"ОЖИДАНИЕ ИГРОКОВ",L"НАСТРОЙКА ГОНКИ",L"ТУРБО",L"ОБГОН",L"ЭСТАФЕТА",L"У ТЕБЯ ДВА УСКОРЕНИЯ НА КРУГ. ИСПОЛЬЗУЙ ИХ С УМОМ, ЧТОБЫ ПОБЕДИТЬ!",L"ОБГОНИ КАК МОЖНО БОЛЬШЕ МАШИН ЗА ОТВЕДЕННОЕ ВРЕМЯ.",L"ПРОВЕЗИ ПАЛОЧКУ ТРИ КРУГА. КАК БЫСТРО ТЫ СМОЖЕШЬ ЕЕ ПЕРЕДАТЬ?"}},
 };
 // Preserve the original English fallback when a pack or its fonts are absent.
 const BYTE fallback[]={0x89,0x3d,0xa0,0xa0};
 if(!queue251(0xe0aa,fallback,sizeof fallback))return 0;
 // The standard font omits the O with circumflex.
 static const wchar_t setupFR[]=L"RÉGLAGE DE LA COURSE";
 memcpy(addon+0x2eec+2*42,setupFR,sizeof setupFR);
 addon[0x1ff4]=0;
 DWORD raw=0,type=0,n=sizeof raw;
 HKEY key;
 if(RegOpenKeyExW(HKEY_LOCAL_MACHINE,L"Software\\Empire Interactive\\Ford Racing 2",0,KEY_QUERY_VALUE,&key)!=ERROR_SUCCESS)return 1;
 LSTATUS status=RegQueryValueExW(key,L"Language",NULL,&type,(BYTE*)&raw,&n);
 RegCloseKey(key);
 if(status!=ERROR_SUCCESS||n!=sizeof raw||type!=REG_DWORD)return 1;
 for(unsigned i=0;i<COUNT(languages);i++)if(raw==languages[i].id){
  const char *ext=languages[i].suffix;
  const char *formats[]={"language\\tlate_%s.dat","fonts\\fontdata.%s","fonts\\fontbase.%s"};
  for(unsigned j=0;j<COUNT(formats);j++){
   char path[64];WIN32_FILE_ATTRIBUTE_DATA attrs;
   snprintf(path,sizeof path,formats[j],ext);
   if(!GetFileAttributesExA(path,GetFileExInfoStandard,&attrs)||!attrs.nFileSizeLow||
      (attrs.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY))return 1;
  }
  // mov eax,index / mov [nativeLanguage],eax, after native key cleanup
  const BYTE select[]={0xb8,languages[i].native,0,0,0,0xa3,0xa0,0xa0,0x54,0};
  if(!queue251(0xe0a6,select,sizeof select)||!queue251(0x11acf4+15,ext,3)||
     !queue251(0x11ad08+15,ext,3))return 0;
  addon[0x1ff4]=(BYTE)(6+i);
  for(unsigned j=0;j<6;j++){
   const wchar_t *s=languages[i].text[j];
   if(wcslen(s)>20)return 0;
   memcpy(addon+0x2a00+252*j,s,(wcslen(s)+1)*sizeof(*s));
  }
  if(expanded)for(unsigned j=0;j<3;j++){
   memcpy(addon+0x6e48+4*j,&languages[i].text[j+6],4);
   memcpy(addon+0x6e00+4*j,&languages[i].text[j+9],4);
  }
  break;
 }
 return 1;
}
