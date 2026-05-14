
/*-----------------------------------------------------------------------*/
 #include "ash_man.h"
/*-----------------------------------------------------------------------*/
 _app app={.magic=0};
/*-----------------------------------------------------------------------*/


 B aaTextReaderProc                    (_textreader*textreader,H li,H chars,VP txt)
 {
 if(chars) {}
 if(textreader) { }
 if(li==0)
  {
  aaDebugf("---------------");
  }
 aaDebugf("   %s",txt);
 return RET_YES;
 }


/*-----------------------------------------------------------------------*/

 B urlEncode                           (VP str,H chars,HP ochars,VP obuf)
 {
 B hex[33];
 Z i,pos;
 BP ins;
 BP ous;

 aaStringCopy(hex,"0123456789abcdef");
 if(chars==0) { aaStringLen(str,&chars); }
 if(ochars)   { *ochars=0; }
 if(obuf)     { aaStringNull(obuf); }
 pos=0;
 ins=(BP)str;
 ous=(BP)obuf;
 for(i=0;i<(Z)chars;i++)
  {
  if(('a'<=ins[i]&&ins[i]<='z')||('A'<=ins[i]&&ins[i]<='Z')||('0'<=ins[i]&&ins[i]<='9'))  {  ous[pos++]=ins[i];   }
  else   {   ous[pos++]='%';   ous[pos++]=hex[ins[i]>>4];   ous[pos++]=hex[ins[i]&15];   }
  }
 ous[pos]=NULL_CHAR;
 if(ochars)   { *ochars=pos; }
 return RET_YES;
 }



/*-----------------------------------------------------------------------*/

 u32 offsetsFromUTF8[6]=
 {
 0x00000000UL,0x00003080UL,0x000E2080UL,0x03C82080UL,0xFA082080UL,0x82082080UL
 };



 C trailingBytesForUTF8[256]=
 {
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
 2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2, 3,3,3,3,3,3,3,3,4,4,4,4,5,5,5,5
 };



 Z utfSeqlen                           (CP s)
 {
 return trailingBytesForUTF8[(unsigned int)(B)s[0]]+1;
 }




 Z utfToucs                            (u32*dest,Z sz,CP src,Z srcsz)
 {
 u32 ch;
 CP src_end=src+srcsz;
 Z nb,i=0;

 while(i<sz-1)
  {
  nb=trailingBytesForUTF8[(B)*src];
  if(srcsz==-1)   {   if(*src==0)          goto done_toucs;   }
  else            {   if(src+nb>=src_end)  goto done_toucs;   }
  ch=0;
  switch (nb)
   {
   case 3: ch+=(B)*src++; ch<<=6;
   case 2: ch+=(B)*src++; ch<<=6;
   case 1: ch+=(B)*src++; ch<<=6;
   case 0: ch+=(B)*src++;
   }
  ch-=offsetsFromUTF8[nb];
  dest[i++]=ch;
  }
 done_toucs:
 dest[i]=0;
 return i;
 }




 Z utfToutf8                           (CP dest,Z sz,u32*src,Z srcsz)
 {
 u32 ch;
 Z i=0;
 CP dest_end=dest+sz;

 while(srcsz<0?src[i]!=0:i<srcsz)
  {
  ch=src[i];
  if(ch<0x80)
   {
   if(dest>=dest_end) return i;
   *dest++=(char)ch;
   }
  else
  if(ch<0x800)
   {
   if(dest>=dest_end-1) return i;
   *dest++=(ch>>6)|0xC0;
   *dest++=(ch&0x3F)|0x80;
   }
  else
  if(ch<0x10000)
   {
   if(dest>=dest_end-2) return i;
   *dest++=(ch>>12)|0xE0;
   *dest++=((ch>>6)&0x3F)|0x80;
   *dest++=(ch&0x3F)|0x80;
   }
  else
  if(ch<0x110000)
   {
   if(dest>=dest_end-3) return i;
   *dest++=(ch>>18)|0xF0;
   *dest++=((ch>>12)&0x3F)|0x80;
   *dest++=((ch>>6)&0x3F)|0x80;
   *dest++=(ch&0x3F)|0x80;
   }
  i++;
  }
 if(dest<dest_end) *dest=NULL_CHAR;
 return i;
 }




 Z utfWcToUtf8                         (CP dest,u32 ch)
 {
 if(ch<0x80)     { dest[0]=(char)ch;   return 1;    }
 if(ch<0x800)    { dest[0]=(ch>>6)|0xC0;  dest[1]=(ch&0x3F)|0x80;  return 2;    }
 if(ch<0x10000)  { dest[0]=(ch>>12)|0xE0; dest[1]=((ch>>6)&0x3F)|0x80;  dest[2]=(ch&0x3F)|0x80;  return 3;  }
 if(ch<0x110000) { dest[0]=(ch>>18)|0xF0; dest[1]=((ch>>12)&0x3F)|0x80; dest[2]=((ch>>6)&0x3F)|0x80;  dest[3]=(ch&0x3F)|0x80;  return 4;  }
 return 0;
 }




 Z utfOffset                           (CP str,Z charnum)
 {
 Z offs=0;
 while(charnum>0&&str[offs])  {  (V)(isUtf(str[++offs])||isUtf(str[++offs])||isUtf(str[++offs])||++offs);  charnum--;  }
 return offs;
 }




 Z utfCharnum                          (CP s,Z offset)
 {
 Z charnum=0,offs=0;
 while(offs<offset&&s[offs])  {  (V)(isUtf(s[++offs])||isUtf(s[++offs])||isUtf(s[++offs])||++offs);  charnum++;  }
 return charnum;
 }




 Z utfStrlen                           (CP s)
 {
 Z count=0,i=0;
 while(utfNextChar(s,&i)!=0)  count++;
 return count;
 }




 u32 utfNextChar                       (CP s,ZP i)
 {
 u32 ch=0;
 Z sz=0;
 do { ch<<=6; ch+=(B)s[(*i)++]; sz++;  } while(s[*i]&&!isUtf(s[*i]));
 ch-=offsetsFromUTF8[sz-1];
 return ch;
 }



 V utfInc                              (CP s,ZP i)
 {
 (V)(isUtf(s[++(*i)])||isUtf(s[++(*i)])||isUtf(s[++(*i)])||++(*i));
 }


 V utfDec                              (CP s,ZP i)
 {
 (V)(isUtf(s[--(*i)])||isUtf(s[--(*i)])||isUtf(s[--(*i)])||--(*i));
 }



 Z utfReadEscapeSequence               (CP str,u32*dest)
 {
 u32 ch;
 C digs[9]="\0\0\0\0\0\0\0\0";
 Z dno=0,i=1;
 ch=(u32)str[0];
 if(str[0]=='n') { ch=L'\n'; } else
 if(str[0]=='t') { ch=L'\t'; } else
 if(str[0]=='r') { ch=L'\r'; } else
 if(str[0]=='b') { ch=L'\b'; } else
 if(str[0]=='f') { ch=L'\f'; } else
 if(str[0]=='v') { ch=L'\v'; } else
 if(str[0]=='a') { ch=L'\a'; } else
 if(str[0]>='0'&&str[0]<='7')
  {
  i=0;
  do { digs[dno++]=str[i++]; } while((str[i]>='0'&&str[i]<='7')&&dno<3);
  ch=strtol(digs,NULL,8);
  }
 else
 if(str[0]=='x')
  {
  while(aaCharIsHex(str[i])&&dno<2) { digs[dno++]=str[i++];     }
  if(dno>0) { ch=strtol(digs,NULL,16); }
  }
 else
 if(str[0]=='u')
  {
  while(aaCharIsHex(str[i])&&dno<4) { digs[dno++]=str[i++];   }
  if(dno>0) { ch=strtol(digs,NULL,16); }
  }
 else
 if(str[0]=='U')
  {
  while(aaCharIsHex(str[i])&&dno<8) {  digs[dno++]=str[i++];     }
  if(dno>0) { ch=strtol(digs,NULL,16); }
  }
 *dest=ch;
 return i;
 }



 Z utfUnescape                         (CP buf,Z sz,CP src)
 {
 Z c=0,amt;
 u32 ch;
 C temp[4];
 while(*src&&c<sz)
  {
  if(*src=='\\') { src++; amt=utfReadEscapeSequence(src,&ch);   }
  else           { ch=(u32)*src; amt=1;                         }
  src+=amt;
  amt=utfWcToUtf8(temp,ch);
  if(amt>sz-c) { break; }
  memcpy(&buf[c],temp,amt);
  c+=amt;
  }
 if(c<sz) buf[c]=NULL_CHAR;
 return c;
 }




 Z utfEscapeWchar                      (CP buf,Z sz,Y ch)
 {
 if(ch==L'\n')  { return snprintf(buf,sz,"\\n");  }
 if(ch==L'\t')  { return snprintf(buf,sz,"\\t");  }
 if(ch==L'\r')  { return snprintf(buf,sz,"\\r");  }
 if(ch==L'\b')  { return snprintf(buf,sz,"\\b");  }
 if(ch==L'\f')  { return snprintf(buf,sz,"\\f");  }
 if(ch==L'\v')  { return snprintf(buf,sz,"\\v");  }
 if(ch==L'\a')  { return snprintf(buf,sz,"\\a");  }
 if(ch==L'\\')  { return snprintf(buf,sz,"\\\\"); }
 if(ch<32||ch==0x7f)  {  oof;  }
 if(ch>0xFFFF)             { return snprintf(buf,sz,"\\U%.8X",(Y)ch);                }
 if(ch>=0x80&&ch<=0xFFFF)  { return snprintf(buf,sz,"\\u%.4hX",(unsigned short)ch);  }
 return snprintf(buf,sz,"%c",(char)ch);
 }



 Z utfEscape                           (CP buf,Z sz,CP src,Z escq)
 {
 Z c=0,i=0,amt;

 while(src[i]&&c<sz)
  {
  if(escq&&src[i]=='"') { amt=snprintf(buf,sz-c,"\\\"");     i++;        }
  else                  { amt=utfEscapeWchar(buf,sz-c,utfNextChar(src,&i));        }
  c+=amt;
  buf+=amt;
  }
 if(c<sz) { *buf=NULL_CHAR; }
 return c;
 }





 Z utfIsLocaleUtf8                     (CP locale)
 {
 const char* cp=locale;
 for(;*cp!='\0'&&*cp!='@'&&*cp!='+'&&*cp!=',';cp++)
  {
  if(*cp=='.')
   {
   const char* encoding=++cp;
   for(;*cp!='\0'&&*cp!='@'&&*cp!='+'&&*cp!=',';cp++);
   if((cp-encoding==5&&!strncmp(encoding,"UTF-8",5))||(cp-encoding==4&&!strncmp(encoding,"utf8",4))) { return 1;  }
   break;
   }
  }
 return 0;
 }



/*-----------------------------------------------------------------------*/




 B httpInfoInit                        (_httpinfo*httpinfo)
 {
 if(httpinfo==NULL) { return RET_MISSINGPARM; }
 aaMemoryFill(httpinfo,sizeof(_httpinfo),0);
 httpinfo->magic=aaHPP(httpInfoInit);
 return RET_YES;
 }





 B httpInfoResultAdd                   (_httpinfo*httpinfo,_httpresult*httpresult)
 {
 if(httpinfo==NULL) { return RET_MISSINGPARM; }
 if(httpinfo->magic!=aaHPP(httpInfoInit)) { return RET_NOTINITIALIZED; }
 if(httpinfo->result_count>=1) { return RET_OVERFLOW; }
 if(httpresult==NULL) { return RET_MISSINGPARM; }
 if(httpinfo->is_finished==YES) { return RET_FINISHED; }
 aaMemoryCopy(&httpinfo->result,sizeof(_httpresult),httpresult);
 httpinfo->result_count++;
 return RET_YES;
 }




 B httpInfoHeaderAdd                   (_httpinfo*httpinfo,_httpheader*httpheader)
 {
 if(httpinfo==NULL) { return RET_MISSINGPARM; }
 if(httpinfo->magic!=aaHPP(httpInfoInit)) { return RET_NOTINITIALIZED; }
 if(httpinfo->header_count>=aaElementCount(httpinfo->header)) { return RET_OVERFLOW; }
 if(httpheader==NULL) { return RET_MISSINGPARM; }
 if(httpinfo->is_finished==YES) { return RET_FINISHED; }
 aaMemoryCopy(&httpinfo->header[httpinfo->header_count],sizeof(_httpheader),httpheader);
 httpinfo->header_count++;
 if(httpheader->field_code==aa_HTTPFIELD_BLANK) { httpinfo->is_finished=YES; }
 return RET_YES;
 }


/*-----------------------------------------------------------------------*/


 B downloadNew                         (_download*download,H jtid,VP host,W port)
 {
 B ret;

 if(download==NULL) { return RET_BADPARM; }
 if(host==NULL) { return RET_BADPARM; }
 aaMemoryFill(download,sizeof(_download),0);
 download->magic=aaHPP(downloadNew);
 download->jtid=jtid;
 aaStringCopy(download->host,host);
 if(port==0) { port=443; }
 download->port=port;
 if((ret=aaQueCreate(&download->i_que.handle))!=YES) { oops; }
 aaQueStatus(download->i_que.handle,&download->i_que.status);
 return RET_YES;
 }





 B downloadDelete                      (_download*download)
 {
 if(download==NULL) { return RET_BADPARM; }
 if(download->magic!=aaHPP(downloadNew)) { return RET_NOTINITIALIZED; }
 if(download->call.handle!=0) { aaNetTcpCallDestroy(download->call.handle); }
 if(download->i_que.handle!=0) { aaQueDestroy(download->i_que.handle); }
// if(download->trd.magic!=0) { aaTextReaderDelete(&download->trd); }
// if(download->dybu.handle!=0) { aaDynbufDestroy(download->dybu.handle); }
 aaMemoryFill(download,sizeof(_download),0);
 return RET_YES;
 }




 B downloadYield                       (_download*download,H ita)
 {
 B ret;
 _httpresult hrs;
 _httpheader hdr;
 B smode;
 H chars,i,todo;
 B buf[_256K];

 if(download==NULL) { return RET_BADPARM; }
 if(download->magic!=aaHPP(downloadNew)) { return RET_NOTINITIALIZED; }
 if(ita<1) { ita=1; }
 ita=3;
 while(ita--)
  {
  switch(download->stage)
   {
   case 0:
   download->stage=100;
   break;

   case 100:
   if((ret=aaNetTcpCallCreate(&download->call.handle,0,0,download->host,0,download->port,1))!=YES) { oops; }
   aaDebugf("download call crezte ch=%i",download->call.handle);
//   aaDebugf("line=%i",__LINE__);
   download->stage=120;
   break;


   case 120:
   aaNetTcpCallStatus(download->call.handle,&download->call.status);
   if(0&&download->call.status.rcve_inactivity>=aaSecs(10)) { oof; }
   if(download->call.status.is_connected!=YES) { break; }
   if(download->call.status.is_ready!=YES) { break; }
   download->stage=130;
   break;



   case 130:
   aaNetTcpCallStatus(download->call.handle,&download->call.status);
   if(0&&download->call.status.rcve_inactivity>=aaSecs(10)) { oof; }
   if(download->call.status.is_closed) {  }
   if((ret=aaQueDiscard(download->i_que.handle,F32))!=YES) { oops; }
   aaQueStatus(download->i_que.handle,&download->i_que.status);
//  download->is_prompt=YES;
   //aaDebugf("slsdl");
   download->stage=140;
   break;



   case 140:
//   aaDebugf(">> %i",aaMathRand32(0,10));
   break;



   case 160:
   aaNetTcpCallStatus(download->call.handle,&download->call.status);
   if(0&&download->call.status.rcve_inactivity>=aaSecs(10)) { oof; }
   if(download->call.status.is_closed) { aaDebugf("cc;l"); }
   if(aaNetTcpCallStringRead(download->call.handle,&chars,&smode,sizeof(buf),buf)!=YES) {  break; }
   //aaDebugf("xx %i %s",chars,buf);
   if(chars==0) { break; }
   if(0)    { aaDebugf(" ");   aaDebugf("RES:  %s",buf);    }
   if((ret=aaNetHttpResultReadFromString(&hrs,chars,buf))!=YES) { oops; }
   httpInfoInit(&download->http_info);
   if((ret=httpInfoResultAdd(&download->http_info,&hrs))!=YES) { oops; }
   download->stage=170;
   break;



   case 170:
   aaNetTcpCallStatus(download->call.handle,&download->call.status);
   if(0&&download->call.status.rcve_inactivity>=aaSecs(10)) { oof; }
   if(download->call.status.is_closed) {  }
   if(aaNetTcpCallStringRead(download->call.handle,&chars,&smode,sizeof(buf),buf)!=YES) {  break; }
   if(0)    {    aaDebugf("HED:  %s",buf);    }
   if((ret=aaNetHttpHeaderReadFromString(&hdr,chars,buf))!=YES) { oops; }
   if((ret=httpInfoHeaderAdd(&download->http_info,&hdr))!=YES) { oops; }
   if(download->http_info.is_finished!=YES) { break; }
   download->is_chunked=NO;
   download->is_content_length=NO;
   aaStringNull(download->content_type);
   aaStringNull(download->location);
   download->stage=190;
   break;




   case 190:
   for(i=0;i<download->http_info.header_count;i++)
    {
    switch(download->http_info.header[i].field_code)
     {
     case aa_HTTPFIELD_CONTENTLENGTH:
     download->is_content_length=YES;
     download->is_chunked=NO;
     download->content_length=download->http_info.header[i].value[0];
     download->content_done=0;
     break;
     case aa_HTTPFIELD_TRANSFERENCODING:
     download->is_chunked=YES;
     download->is_content_length=NO;
     download->content_done=0;
     break;
     case aa_HTTPFIELD_LOCATION:
     aaStringCopy(download->location,download->http_info.header[i].data);
     break;
     case aa_HTTPFIELD_CONTENTTYPE:
     aaStringCopy(download->content_type,download->http_info.header[i].data);
     break;
     }
    }
   if(0)
    {
    if(1&&download->is_chunked==YES)        { aaDebugf("chunkedz"); }
    if(1&&download->is_content_length==YES) { aaDebugf("conlen: %i",download->content_length);  }
    }
   //download->is_prompt=YES;
   if(download->is_chunked==YES)        { download->stage=230; break; }
   if(download->is_content_length==YES) { download->stage=320; break; }
   oof;
   download->stage=440;
   break;




   case 230:
   aaNetTcpCallStatus(download->call.handle,&download->call.status);
   if(0&&download->call.status.rcve_inactivity>=aaSecs(10)) { oof; }
   if(download->call.status.is_closed) {  }
   //aaDebugf("csr");
   if(aaNetHttpChunkSizeRead(download->call.handle,&download->chunk_size)!=YES) { break; }
   download->chunk_done=0;
   if(download->chunk_size==0)
    {
    if(0) { aaDebugf("cs=%i",download->chunk_size); }
    download->stage=2000;
    break;
    }
   if(0) { aaDebugf("chunk size=%i",download->chunk_size); }
   download->stage=240;
   break;



   case 240:
   aaNetTcpCallStatus(download->call.handle,&download->call.status);
   if(0&&download->call.status.rcve_inactivity>=aaSecs(10)) { oof; }
   if(download->call.status.is_closed) { }
   todo=download->chunk_size-download->chunk_done;
   if(todo==0)
    {
    ///aaLog(-555,"%s %-5i  secs=%.4f  ms=%.4f todo 0000",__func__,__LINE__,aaSecsRunning()/1.0,aaMsRunning()/1.0);
    aaDebugf("%s %-5i  secs=%.4f  ms=%.4f todo 0000",__func__,__LINE__,aaSecsRunning()/1.0,aaMsRunning()/1.0);
    download->stage=230;
    break;
    }
   if(todo>download->call.status.rcve_bytes)  {   todo=download->call.status.rcve_bytes;  }
    //  aaDebugf("todo=%i",todo);
   if(todo==0) { break; }
   if((ret=aaNetTcpCallRead(download->call.handle,(H)todo,buf))!=YES) { oops; }
   buf[(H)todo]=NULL_CHAR;
   //aaDebugf("> %s",buf);

   aaQueWrite(download->i_que.handle,todo,buf);
   aaQueStatus(download->i_que.handle,&download->i_que.status);
   download->chunk_done+=(H)todo;
   todo=download->chunk_size-download->chunk_done;
   //aaDebugf("TTTtodo left=%i",todo);
   if(todo==0)    {    download->stage=230;    break;    }
   break;


   case 320:
   aaNetTcpCallStatus(download->call.handle,&download->call.status);
   if(0&&download->call.status.rcve_inactivity>=aaSecs(10)) { oof; }
   if(download->call.status.is_closed)    {   }
   todo=download->content_length-download->content_done;
   //if(aaMathRand32(0,20)==0) { aaDebugf("320, todo=%i",todo); }
   if(todo==0)    { download->stage=2000; break; }
   if(todo>=_128K) { todo=_128K; }
   if(todo>=download->call.status.rcve_bytes) { todo=download->call.status.rcve_bytes; }
   if(todo==0)    { break; }
   if((ret=aaNetTcpCallRead(download->call.handle,(H)todo,buf))!=YES) { oops; }
   buf[todo]=0;
   //aaDebugf("z %s",buf);

//   if((ret=aaDynbufAppend(download->dybu.handle,todo,buf))!=YES) { oops; }
 //  aaDynbufStatus(download->dybu.handle,&download->dybu.status);
   ///aaDebugf("mdyn=bu=%i",download->dybu.status.bytes_used);
   aaQueWrite(download->i_que.handle,todo,buf);
   aaQueStatus(download->i_que.handle,&download->i_que.status);
   download->content_done+=todo;
   break;



   case 440:
   aaNetTcpCallStatus(download->call.handle,&download->call.status);
   if(0&&download->call.status.rcve_inactivity>=aaSecs(10)) { oof; }
   if(download->call.status.is_closed)
    {
    if(download->call.status.rcve_bytes==0) { break; }
    }
   todo=download->call.status.rcve_bytes;
   if(todo==0)
    {
    if(download->call.status.is_closed!=YES) { break; }
    download->stage=2000;
    break;
    }
   if(todo>=_128K) { todo=_128K; }
   if(todo>=download->call.status.rcve_bytes) { todo=download->call.status.rcve_bytes; }
   if(todo==0)   { break; }
   if((ret=aaNetTcpCallRead(download->call.handle,(H)todo,buf))!=YES) { oops; }
   buf[todo]=0;
   aaQueWrite(download->i_que.handle,todo,buf);
   aaQueStatus(download->i_que.handle,&download->i_que.status);
   download->content_done+=todo;
   break;



   case 2000:
   if(0) { aaDebugf("ct=%s",download->content_type); }
   aaQueStatus(download->i_que.handle,&download->i_que.status);
   if(0) { aaDebugf("que %i tot=%I64d %I64d",download->i_que.status.bytes,download->i_que.status.total_bytes_read,download->i_que.status.total_bytes_written); }
   download->stage=2020;
   break;



   case 2020:
   aaNetTcpCallStatus(download->call.handle,&download->call.status);
   if(download->call.status.is_closed)
    {
    }
   if(download->is_complete!=YES)
    {
    //aaDebugf("download 2020 is complete");
    download->is_complete=YES;
    //download->is_prompt=YES;
    for(i=0;i<download->http_info.header_count;i++)
     {
     switch(download->http_info.header[i].field_code)
      {
      case aa_HTTPFIELD_LOCATION:
      aaDebugf(" \"%s\",",download->http_info.header[i].data);
      break;
      }
     }
    download->stage=140;
    ///aaDebugf("waiting again");
    break;
  // downloadDelete(&dl);
    }
   break;
   }
  }
 return RET_YES;
 }





 B downloadRequest                     (_download*download,VP fmt,...)
 {
 //B ret;
 aaVargsf32K(fmt);
 if(download==NULL) { return RET_BADPARM; }
 if(download->magic!=aaHPP(downloadNew)) { return RET_NOTINITIALIZED; }
 //if(download->is_prompt!=YES)  {  download->is_prompt=YES;  }
 /*
 if(download->is_prompt!=YES)
  {
  aaDebugf(" ");
  aaDebugf("not ready   downloadRequest line=%i is_prompt!=YES",__LINE__);
  return RET_NOTREADY;
  }
 */
 aaNetTcpCallWritef(download->call.handle,"%s",str32k.buf);
 aaNetTcpCallStatus(download->call.handle,&download->call.status);
 download->stage=160;
 //download->is_prompt=NO;
 download->is_complete=NO;
// aaDebugf(" ");
/// aaDebugf("download request %s, is_complete=%i",str32k.buf,download->is_complete);
//   if((ret=aaQueDiscard(download->i_que.handle,F32))!=YES) { oops; }
 //  aaQueStatus(download->i_que.handle,&download->i_que.status);

 return RET_YES;
 }




 B downloadRead                        (_download*download,H bytes,VP data)
 {
 B ret;
 if(download==NULL) { return RET_BADPARM; }
 if(download->magic!=aaHPP(downloadNew)) { return RET_NOTINITIALIZED; }
 aaQueStatus(download->i_que.handle,&download->i_que.status);
 if((ret=aaQueRead(download->i_que.handle,bytes,data))!=YES) { oops; }
 aaQueStatus(download->i_que.handle,&download->i_que.status);
 return RET_YES;
 }



#if 0
 B doDownloadRequest                   (_download*dl,H bytes)
 {
 B ret;
 B cmd[_32K];
 aaStringNull(cmd);
 aaStringAppendf(cmd,"POST /v1/messages HTTP/1.1\r\n");
 aaStringAppendf(cmd,"Host: %s\r\n",dl->host);
 aaStringAppendf(cmd,"x-api-key: %s\r\n",CLAUDE_KEY);
 aaStringAppendf(cmd,"anthropic-version: 2023-06-01\r\n");
 aaStringAppendf(cmd,"content-type: application/json\r\n");
 aaStringAppendf(cmd,"content-length: %i\r\n",bytes);
 aaStringAppendf(cmd,"\r\n");
 if((ret=downloadRequest(dl,"%s",cmd))!=YES) { oops; }
 return RET_YES;
 }

#endif

/*-----------------------------------------------------------------------*/



 B stunnerNew                          (_stunner*stunner,VP thishost)
 {
 if(stunner==NULL)  { return RET_MISSINGPARM; }
 if(thishost==NULL) { return RET_MISSINGPARM; }
 aaMemoryFill(stunner,sizeof(_stunner),0);
 stunner->magic=aaHPP(stunnerNew);
 stunner->stage=100;
 aaStringCopy(stunner->this_host,thishost);
 return RET_YES;
 }




 B stunnerDelete                       (_stunner*stunner)
 {
 if(stunner==NULL) { return RET_MISSINGPARM; }
 if(stunner->magic!=aaHPP(stunnerNew)) { return RET_NOTINITIALIZED; }
 if(stunner->dns.handle)     {  aaNetDnsDestroy(stunner->dns.handle);  stunner->dns.handle=0;  }
 if(stunner->stun.handle)    {  aaNetStunClientDestroy(stunner->stun.handle);  stunner->stun.handle=0;  }
 if(stunner->udp[0].handle)  {  aaNetUdpDestroy(stunner->udp[0].handle);  stunner->udp[0].handle=0;  }
 aaMemoryFill(stunner,sizeof(_stunner),0);
 return RET_YES;
 }




 B stunnerYield                        (_stunner*stunner,H ita)
 {
 B ret;
 H i,pos;
 B txt[_1K];
 B etc[8][_1K];
 Q el;

 if(stunner==NULL) { return RET_MISSINGPARM; }
 if(stunner->magic!=aaHPP(stunnerNew)) { return RET_NOTINITIALIZED; }
 if(ita==0) { ita=1; }
 ita=1;
 while(ita--)
  {
  switch(stunner->stage)
   {
   case 100:
   stunner->stage=110;
   break;

   case 110:
   if((ret=aaNetDnsCreate(&stunner->dns.handle,stunner->this_host,aa_DNS_MODE_A,1))!=YES) { oops; }
   aaNetDnsStatus(stunner->dns.handle,&stunner->dns.status);
   stunner->stage=120;
   break;

   case 120:
   aaNetDnsStatus(stunner->dns.handle,&stunner->dns.status);
   if(stunner->dns.status.is_inprogress==YES) { break; }
   if(stunner->dns.status.is_notfound)   { aaDebugf("STUNNER: %s not found",stunner->dns.status.query);     stunner->stage=230; break; }
   if(stunner->dns.status.is_failed)     { aaDebugf("STUNNER: %s lookup failed",stunner->dns.status.query); stunner->stage=230; break; }
   if(stunner->dns.status.is_found!=YES) {  break; }
   for(i=0;i<32;i++)    {    if(stunner->dns.status.type[i]==0) { continue; }    }
   stunner->dns_index=0;
   stunner->stage=130;
   break;

   case 130:
   if((i=stunner->dns_index)>=32) { oof; break; }
   if(stunner->dns.status.type[i]!=aa_DNS_MODE_A) { stunner->dns_index++; break; }
   aaNetIpToString(stunner->dns.status.ip[i],stunner->naikapa_dot);
   aaNetDnsDestroy(stunner->dns.handle);
   stunner->dns.handle=0;
   stunner->is_finished=YES;
   stunner->stage=150;
   break;


   case 150:
   if((ret=aaNetDnsCreate(&stunner->dns.handle,STUN_HOST,aa_DNS_MODE_A,1))!=YES) { oops; }
   aaNetDnsStatus(stunner->dns.handle,&stunner->dns.status);
   stunner->stage=200;
   break;

   case 200:
   aaNetDnsStatus(stunner->dns.handle,&stunner->dns.status);
   if(stunner->dns.status.is_inprogress==YES) { break; }
   if(stunner->dns.status.is_notfound)   { aaDebugf("STUNNER: %s not found",stunner->dns.status.query);     stunner->stage=230; break; }
   if(stunner->dns.status.is_failed)     { aaDebugf("STUNNER: %s lookup failed",stunner->dns.status.query); stunner->stage=230; break; }
   if(stunner->dns.status.is_found!=YES) { break; }
   for(i=0;i<32;i++)    {    if(stunner->dns.status.type[i]==0) { continue; }    }
   stunner->dns_index=0;
   stunner->stage=210;
   break;

   case 210:
   i=stunner->dns_index;
   if(i>=32) { aaDebugf("STUNNER: all dns_index's tested"); stunner->stage=330; break; }
   if(stunner->dns.status.type[i]!=aa_DNS_MODE_A) { stunner->dns_index++; break; }
   aaNetIpToString(stunner->dns.status.ip[i],txt);
   if((ret=aaNetUdpCreateAny(&stunner->udp[0].handle,0,1024,38192))!=YES) { oops; }
   aaNetUdpStatus(stunner->udp[0].handle,&stunner->udp[0].status);
   aaNetAdrToString(&stunner->udp[0].status.local_adr,txt);
   if((ret=aaNetStunClientCreate(&stunner->stun.handle,stunner->udp[0].handle,stunner->dns.status.ip[i],19302))!=YES)
    {
    oops;
    appQuit();
    }
   stunner->stage=220;
   break;


   case 220:
   aaNetUdpStatus(stunner->udp[0].handle,&stunner->udp[0].status);
   if((ret=aaNetStunClientStatus(stunner->stun.handle,&stunner->stun.status))!=YES) { oops; }
   if(stunner->stun.status.is_complete!=YES) { break; }
   aaNetAdrToString(&stunner->stun.status.local_adr,etc[0]);
   aaNetAdrToString(&stunner->stun.status.server_adr,etc[1]);
   aaNetAdrToString(&stunner->stun.status.other_adr,etc[2]);
   aaNetAdrToString(&stunner->stun.status.mapped_adr,etc[3]);
   aaNetAdrToString(&stunner->stun.status.remapped_adr,etc[4]);
   aaStringCopy(stunner->dot,etc[4]);
   aaStringFindChar(stunner->dot,0,&pos,':',YES,0,YES);;
   stunner->dot[pos]=0;
   if(stunner->public_dot[0]!=NULL_CHAR)
    {
    if(aaStringICompare(stunner->public_dot,stunner->dot,0)!=YES) { aaNote(0,"ip changed %s to %s",stunner->public_dot,stunner->dot); }
    }
   aaStringCopy(stunner->public_dot,stunner->dot);
   aaNetStunClientDestroy(stunner->stun.handle);
   stunner->stun.handle=0;
   if((ret=aaNetUdpDestroy(stunner->udp[0].handle))!=YES) { oops; }
   stunner->udp[0].handle=0;
   #if 1
   aaDebugf("public_dot=[%s]  this_host=[%s]  naikapa_dot=[%s]",stunner->public_dot,stunner->this_host,stunner->naikapa_dot);
   #endif
   if(aaStringICompare(stunner->public_dot,stunner->naikapa_dot,0)!=YES) { aaNote(0,"public_ip %s mismatch with naikapa %s ",stunner->public_dot,stunner->naikapa_dot); }
   stunner->stage=230;
   break;

   case 230:
   case 330:
   aaNetDnsDestroy(stunner->dns.handle);
   stunner->dns.handle=0;
   stunner->is_finished=YES;
   stunner->ms=aaMsRunning();
   if(stunner->stage==230) { stunner->is_success=YES; stunner->stage=500; }
   else                    { stunner->is_failure=YES; stunner->stage=500; }
   #if 1
   aaDebugf("stunner , success=%i , failure=%i",stunner->is_success,stunner->is_failure);
   #endif
   break;

   case 500:
   if(aaHz(0.2))
    {
    el=aaMsRunning()-stunner->ms;
    if(el<10000) { break; }
    }
   else {  break;   }
   stunner->stage=100;
   return YES;
   }
  }
 return RET_YES;
 }




/*-----------------------------------------------------------------------*/



 B serverChatWritef                    (VP fmt,...)
 {
 aaVargsf32K(fmt);
 aaQueWritef(app.server_chat_que.handle,"%s\r\n",str32k.buf);
 aaQueStatus(app.server_chat_que.handle,&app.server_chat_que.status);
 return RET_YES;
 }





 B serverChatProg                      (H ci,_servercalldata*tscd)
 {
 B ret;
 _servercalldata*scd;
 _websockethdr wockhdr;
 B wockdata[_128K];
 _textreader trd;
 H lip,chars;
 B pcmd[_32K];
 B pval[_32K];
 B str[_32K];
 N which[6];

 if(ci)   {}
 if(tscd) {}
   while(1)
    {
    scd=(_servercalldata*)&app.server_calldata[app.the_server.call.status.index];
    if(aaQueStringRead(app.server_chat_que.handle,&chars,0,sizeof(str),str)==RET_YES)
     {
     aaStringReplaceChar(str,0,SQUOTE_CHAR,DQUOTE_CHAR);
     serverPktWritef(0x01,1,"{%s}",str);
     }
    if((ret=serverPktRead(&wockhdr,wockdata))!=RET_YES) { break; }
    wockdata[wockhdr.bytes]=0;
    if((ret=aaJsonToTextReaderQuick(wockhdr.bytes,wockdata,&trd))!=YES) { oops; }
    if(1)  { aaTextReaderDump(&trd,aaTextReaderProc); }
    aaTextReaderLineFind(&trd,0,&lip,pcmd,"cmd");
    aaStringDeleteChar(pcmd,0,0);
    aaStringUnQuote(pcmd,0,0);
    aaTextReaderLineFind(&trd,0,&lip,pval,"val");
    aaStringDeleteChar(pval,0,0);
    aaStringUnQuote(pval,0,0);
    aaStringIsIString(pcmd,&which[0],"fromchat",0);
    serverChatWritef("'cmd':'sect','val':'hello %s dude'",pval);
    if(which[0]==0)
     {
     //serverChatWritef("'cmd':'sect','val':'hello dude'");
     switch(scd->stag)
      {
      case 0:
      break;
      }
     }
    break;

    /**
    //serverChatWritef("'val':'Yeah I got %s'",pval);
    //serverChatWritef("'val':'hello dude'");
    serverChatWritef("'cmd':'sect','val':'hello dude'");
    if(which[0]==0)
     {
     switch(scd->stag)
      {
      case 0:
      //aaStringCopyf(out,"\"cmd\":\"changegui\",\"val\":\"newdix\"");
      //serverPktWritef(0x01,1,"{%s}",out);
      scd->stag=10;
      break;
      }
     break;
     }
    break;
    */
    }
 return RET_YES;
 }






 B serverProcessor                     (V)
 {
 H ci;
 _servercalldata*tscd;
 Q el;

 if(aaNetWebsocketServerYield(&app.the_server,0)!=YES) { return RET_NO; }
 ci=app.the_server.call.status.index;
 tscd=(_servercalldata*)&app.server_calldata[ci];
 if(tscd) {}

 if(app.the_server.scd->is_close!=0||app.the_server.scd->is_closing!=0)
  {
  aaDebugf("call next %i is close=%i is closing=%i  ci=%i phz=%i rdy=%i",app.the_server.call.handle,app.the_server.scd->is_close,app.the_server.scd->is_closing,ci,tscd->phaz,app.the_server.scd->is_ready);
  aaQueDestroy(tscd->que_inp.handle);
  aaQueDestroy(tscd->que_out.handle);
  aaMemoryFill(tscd,sizeof(_servercalldata),0);
  aaDebugf("line=%i %s",__LINE__,__FILE__);
  if(aaNetWebsocketServerCallClose(&app.the_server)!=YES) { oof; }
  return RET_NOTREADY;
  }

  if(tscd->phaz>=1000)
   {
   aaQueStatus(tscd->que_inp.handle,&tscd->que_inp.status);
   aaQueStatus(tscd->que_out.handle,&tscd->que_out.status);
   }

  switch(tscd->phaz)
   {
   case 0:
   if(app.the_server.scd->sys_flag!=1)
    {
    if(app.the_server.scd->wock.x_forwarded_for[0]==0) {  break; }
    aaNetWebsocketServerPktWritef(&app.the_server,0x01,YES,"{\"cmd\":\"xfwd\",\"val\":\"%s\"}",app.the_server.scd->wock.x_forwarded_for);
    if(0) aaDebugf("sent xfwd %s",app.the_server.scd->wock.x_forwarded_for);
    if(1) aaDebugf("url=%s",app.the_server.scd->wock.url);
    app.the_server.scd->sys_flag=1;
    aaMemoryFill(tscd,sizeof(_servercalldata),0);
    tscd->call_handle=app.the_server.call.handle;
    tscd->call_index=ci;
    tscd->call_number=app.the_server.call.status.number;
    tscd->call_session=app.the_server.call.status.session;
    aaQueCreate(&tscd->que_inp.handle);
    aaQueCreate(&tscd->que_out.handle);
    aaQueStatus(tscd->que_inp.handle,&tscd->que_inp.status);
    aaQueStatus(tscd->que_out.handle,&tscd->que_out.status);
    if(0) aaDebugf("new incoming cal ch=%i",tscd->call_handle);
    tscd->phaz=999;
    //tscd->phaz=1000;
    break;
    }
   break;


   case 60: aaDebugf("ph=%i",tscd->phaz); tscd->phaz++; break;
   case 61: tscd->phaz++; break;
   case 62: tscd->phaz++; break;
   case 63: tscd->phaz++; break;
   case 64: tscd->phaz++; break;
   case 65: tscd->phaz++; break;
   case 66:
   aaDebugf("66 calling callclose");
   if(aaNetWebsocketServerCallClose(&app.the_server)!=YES) { oof; }
   break;

   case 70:
   el=aaMsRunning()-app.the_server.scd->ums;
   if(el>=3000) { aaDebugf("ustage 70 el=%I64d",el); tscd->phaz=60;   }
   break;

   case 999:
   serverChatWritef("'cmd':'sect','val':'123<br>djdjd<br>'");
   //serverChatWritef("'cmd':'sect','val':'123<br>djdjd<br>'");
   //serverChatWritef("'cmd':'sect','val':'123<br>djdjd<br>'");
   //serverChatWritef("'cmd':'sect','val':'123<br>djdjd<br>'");
   tscd->phaz=1000;

   case 1000:
   serverChatProg(ci,tscd);
   break;
   }
 return RET_YES;
 }





 B serverPktWrite                      (B oc,B ff,H bytes,VP data)
 {
 B ret;
 if((ret=aaNetWebsocketServerPktWrite(&app.the_server,oc,ff,bytes,data))!=RET_YES) { oops; }
 return RET_YES;
 }




 B serverPktWritef                     (B oc,B ff,VP fmt,...)
 {
 aaVargsf256K(fmt);
 return(serverPktWrite(oc,ff,str256k.len,str256k.buf));
 }





 B serverPktRead                       (_websockethdr*wockhdr,VP wockdata)
 {
 B ret;
 BP bp;
 if((ret=aaNetWebsocketServerPktRead(&app.the_server,wockhdr,wockdata))!=RET_YES) { return ret; }
 bp=(BP)wockdata;
 bp[wockhdr->bytes]=NULL_CHAR;
 return RET_YES;
 }


/*-----------------------------------------------------------------------*/



 B aaSdpParse                          (_sdp*sdp,H bytes,VP data)
 {
 B bufa[_2K];
 B bufb[_2K];
 H count,pos,t,len;
 B ch;
 _offlen offlen[20];
 BP bp;

 if(sdp==NULL)            { return RET_MISSINGPARM;   }
 if(bytes!=0&&data==NULL) { return RET_MISSINGPARM;   }
 if(bytes==0)             { aaStringLen(data,&bytes); }
 aaMemoryFill(sdp,sizeof(_sdp),0);
 aaStringSplitChar(data,bytes,'=',NO,YES,0,YES,bufa,bufb);
 aaStringFirstCharNonVisibleRemove(bufa,0);
 aaStringFirstCharNonVisibleRemove(bufb,0);
 aaStringCopyf(sdp->type,"%s",bufa);
 aaStringCopyf(sdp->value,"%s",bufb);
 aaMemoryFill(&offlen,sizeof(offlen),0);
 count=0;
 if(bufa[1]==NULL_CHAR)
  {
  bp=(BP)sdp->value;
  pos=0;
  sdp->token_offlen[count].off=pos;
  sdp->token_offlen[count].len=0;
  while(1)
   {
   ch=bp[pos];
   len=pos-sdp->token_offlen[count].off;
   if(ch==NULL_CHAR)
    {
    if(len>0) { sdp->token_offlen[count].len=len;  count++;  pos++;    }
    break;
    }
   if(ch!=SPACE_CHAR) { pos++; continue; }
   sdp->token_offlen[count].len=len;
   count++;
   pos++;
   sdp->token_offlen[count].off=pos;
   sdp->token_offlen[count].len=0;
   }
  sdp->token_count=count;
  for(t=0;t<sdp->token_count;t++)
   {
   aaStringNCopy(sdp->token[t],&bp[sdp->token_offlen[t].off],sdp->token_offlen[t].len,YES);
   }
  }
 return RET_YES;
 }


/*-----------------------------------------------------------------------*/



 B aaNetSipResultReadFromString        (_sipresult*sipresult,H bytes,VP str)
 {
 H chars,val;
 B txt[_2K],token[2][_2K];

 if(sipresult==NULL) { return RET_BADPARM; }
 sipresult->is_success=NO;
 sipresult->is_failed=NO;
 if(str==NULL) { return RET_BADPARM; }
 if(bytes==0) { aaStringLen(str,&bytes); }
 if(bytes==0) { return RET_BADPARM; }
 chars=bytes;
 aaMemoryFill(sipresult,sizeof(_sipresult),0);
 if(chars>512) { sipresult->is_failed=YES; return RET_FAILED; }
 aaStringCopy(txt,str);
 if(chars>1)
  {
  aaStringReplaceChar(txt,chars,HTAB_CHAR,SPACE_CHAR);
  aaStringRemoveMultipleSpaces(txt,chars,NO);
  aaStringLen(txt,&chars);
  }
 if(chars<11)           {  sipresult->is_failed=YES; return RET_FAILED; }
 if(txt[7]!=SPACE_CHAR) {  sipresult->is_failed=YES; return RET_FAILED; }
 if(aaStringIsNumerical(&txt[8],0,0,3)!=RET_YES)  {      sipresult->is_failed=YES;  return RET_FAILED; }
 aaStringNCopy(&token[0],&txt[0],7,YES);
 aaStringNCopy(&token[1],&txt[8],3,YES);
 aaStringLower(token[0],0,NULL);
 aaStringToNumber(token[1],3,&val,NULL,0,0);
 sipresult->code=val;
 sipresult->is_success=YES;
 return RET_YES;
 }






 B aaNetSipHeaderReadFromString        (_sipheader*sipheader,H bytes,VP str)
 {
 if(sipheader==NULL) { return RET_BADPARM; }
 sipheader->is_success=NO;
 sipheader->is_failed=NO;
 sipheader->field[0]=NULL_CHAR;
 sipheader->data_bytes=0;
 sipheader->data[0]=NULL_CHAR;
 if(str==NULL) { return RET_BADPARM; }
 if(bytes==0) { aaStringLen(str,&bytes); }
 if(bytes==0) { sipheader->is_success=YES;  return RET_YES;  }
 aaStringSplitChar(str,bytes,':',NO,YES,0,YES,sipheader->field,sipheader->data);
 aaStringFirstCharNonVisibleRemove(sipheader->data,0);
 aaStringLen(sipheader->data,&sipheader->data_bytes);
 sipheader->is_success=YES;
 return RET_YES;
 }







 B sip_MsgClear                        (_sip*sip,B doauth)
 {
 if(sip==NULL) { return RET_MISSINGPARM; }
 if(sip->magic!=aaHPP(sipNew)) { return RET_NOTINITIALIZED; }
 if(doauth)
  {
  aaStringNull(sip->auth_nonce);
  aaStringNull(sip->auth_cnonce);
  aaStringNull(sip->auth_opaque);
  aaStringNull(sip->auth_response);
  sip->needs_auth=NO;
  }
 sip->msg_lines=0;
 sip->content_length=0;
 sip->content_done=0;
 sip->res_code=0;
 sip->reader_stage=100;
 sip->is_msg_ready=NO;
 return RET_YES;
 }




 B sip_Reader                          (_sip*sip,H ita)
 {
 B ret;
 _str8k str;
 H cur_off,todo;
 _sipresult sipres;
 _sipheader siphed;
 B bufa[_2K];
 B bufb[_2K];
 B bufc[_2K];
 H ip;
 _sdp sdp;

 if(sip==NULL) { return RET_MISSINGPARM; }
 if(sip->magic!=aaHPP(sipNew)) { return RET_NOTINITIALIZED; }
 if(ita==0) { ita=1; }
 while(ita--)
  {
  if(sip->is_msg_ready==YES) { break; }
  switch(sip->reader_stage)
   {
   case 0:
   sip->msg_lines=0;
   sip->content_length=0;
   sip->content_done=0;
   aaStringNull(sip->auth_nonce);
   aaStringNull(sip->auth_cnonce);
   aaStringNull(sip->auth_opaque);
   aaStringNull(sip->auth_response);
   sip->needs_auth=NO;
   sip->is_msg_ready=NO;
   sip->res_code=0;
   sip->reader_stage=100;
   break;

   case 100:
   aaNetTcpCallStatus(sip->call.handle,&sip->call.status);
   if(sip->call.status.is_closed)
    {
    aaDebugf("!!!!!!! line=%i closed rcv=%i",__LINE__,sip->call.status.rcve_bytes);
    }
   if(aaNetTcpCallStringRead(sip->call.handle,&str.len,0,_8K,str.buf)!=YES) { break; }
   if(0) aaDebugf("sip_reader: msg_lines=%-3i %s",sip->msg_lines,str.buf);
   if(sip->msg_lines==0&&str.len>0)
    {
    if((ret=aaNetSipResultReadFromString(&sipres,str.len,str.buf))!=YES) { oops; }
    sip->res_code=sipres.code;
    }
   else
   if(sip->msg_lines>0&&str.len>0)
    {
    if((ret=aaNetSipHeaderReadFromString(&siphed,str.len,str.buf))!=YES) { oops; }
    //aaDebugf("%s=%s",siphed.field,siphed.data);
    if(aaStringICompare(siphed.field,"call-id",0)==YES)
     {
     }
    if(aaStringICompare(siphed.field,"content-length",0)==YES)
     {
     aaStringToNumber(siphed.data,0,&sip->content_length,0,0,0);
     }
    if(aaStringICompare(siphed.field,"Proxy-Authenticate",0)==YES)
     {
     aaStringCopy(bufb,siphed.data);
     aaStringSplitChar(bufb,0,',',NO,YES,1,YES,0,bufa);
     aaStringSplitChar(bufa,0,',',NO,YES,0,YES,bufb,bufc);
     aaStringDeleteCharsTillChar(bufb,0,'=',NO,0);
     aaStringDeleteCharsTillChar(bufc,0,'=',NO,0);
     aaStringUnQuote(bufb,0,0);
     aaStringUnQuote(bufc,0,0);
     aaStringCopy(sip->auth_nonce,bufb);
     aaStringCopy(sip->auth_opaque,bufc);
     sip->needs_auth=YES;
     }
    }
   cur_off=sip->msg_offlen[sip->msg_lines].off;
   aaStringNCopy(&sip->msg_buffer[cur_off],str.buf,str.len,YES);
   sip->msg_offlen[sip->msg_lines].len=str.len;
   cur_off+=str.len+1;
   if(sip->msg_lines==0) {   sip->msg_type[sip->msg_lines]=1;  }
   else                  {   sip->msg_type[sip->msg_lines]=2;  }
   sip->msg_lines++;
   sip->msg_offlen[sip->msg_lines].off=cur_off;
   if(str.len==0)
    {
    sip->msg_offlen[sip->msg_lines].len=0;
    if(sip->content_length==0) {   sip->reader_stage=200; }
    else                       {   sip->reader_stage=120; }
    break;
    }
   break;


   case 120:
   todo=sip->content_length-sip->content_done;
   if(todo==0)    {    sip->reader_stage=200;    break;    }
   if(aaNetTcpCallStringRead(sip->call.handle,&str.len,0,_8K,str.buf)!=YES) { break; }
   if(0) aaDebugf("%s",str.buf);
   if((ret=aaSdpParse(&sdp,str.len,str.buf))!=YES) { oops; }
   if(0) aaDebugf("%s",str.buf);
   if(sdp.token_count==3)
    {
    if(aaStringCompare(sdp.type,"c",0)==YES)
     {
     if(aaStringCompare(sdp.token[0],"IN",0)==YES&&aaStringCompare(sdp.token[1],"IP4",0)==YES)
      {
      aaNetIpFromString(sdp.token[2],&ip);
      if(ip!=0)
       {
       if(0) aaDebugf("%s",str.buf);
       sip->exp_rem_ip=ip;
       if(0) aaDebugf("expecting from %s",sdp.token[2]);
       }
      }
     }
    }
   cur_off=sip->msg_offlen[sip->msg_lines].off;
   aaStringNCopy(&sip->msg_buffer[cur_off],str.buf,str.len,YES);
   sip->msg_offlen[sip->msg_lines].len=str.len;
   cur_off+=str.len+1;
   sip->msg_type[sip->msg_lines]=3;
   sip->msg_lines++;
   sip->msg_offlen[sip->msg_lines].off=cur_off;
   sip->content_done+=(str.len+2);
   break;


   case 200:
   sip->is_msg_ready=YES;
   break;
   }
  }
 return RET_YES;
 }







 B sip_Register                        (_sip*sip)
 {
 _str4k hed;
 _str4k bod;
 B bufa[_2K];
 B siga[_2K];
 B sigb[_2K];
 B dot[_1K];

 if(sip==NULL) { return RET_MISSINGPARM; }
 if(sip->magic!=aaHPP(sipNew)) { return RET_NOTINITIALIZED; }
 hed.len=0; hed.buf[hed.len]=NULL_CHAR;
 bod.len=0; bod.buf[bod.len]=NULL_CHAR;
 aaStringCopy(dot,sip->call.status.local_dot);
 //aaDebugf("SIP reg = %s, %s",sip->call.status.local_dot,sip->call.status.remote_dot);
 aaStringAppendfLen(hed.buf,&hed.len,"REGISTER sip:%s;transport=tcp SIP/2.0\r\n",sip->domain);
 aaStringAppendfLen(hed.buf,&hed.len,"Via: SIP/2.0/TCP %s;branch=%u\r\n",dot,sip->my_branch);
 aaStringAppendfLen(hed.buf,&hed.len,"Max-Forwards: 70\r\n");
 aaStringAppendfLen(hed.buf,&hed.len,"From: <sip:%s@%s>\r\n",sip->user,sip->domain);
 aaStringAppendfLen(hed.buf,&hed.len,"To: <sip:%s@%s>\r\n",sip->user,sip->domain);
 aaStringAppendfLen(hed.buf,&hed.len,"Call-ID: %s\r\n",sip->call_id);
 aaStringAppendfLen(hed.buf,&hed.len,"CSeq: %i REGISTER\r\n",sip->cseq_counter);
 aaStringAppendfLen(hed.buf,&hed.len,"User-Agent: %s\r\n",sip->user_agent);
 aaStringAppendfLen(hed.buf,&hed.len,"Supported: outbound, path\r\n");
 if(sip->needs_auth)
  {
  aaStringRandomSet(sip->auth_cnonce,32,0,0,1,1);
  aaStringCopyf(bufa,"%s:%s:%s",sip->user,TWILL_SIP_HOST,sip->pass);
  aaDigestQuickf(aa_DIGESTTYPE_Md5,NULL,siga,"%s",bufa);
  aaStringCopyf(bufa,"REGISTER:sip:%s;transport=tcp",TWILL_SIP_DOMAIN);
  aaDigestQuickf(aa_DIGESTTYPE_Md5,NULL,sigb,"%s",bufa);
  aaStringCopyf(bufa,"%s:%s:00000001:%s:auth:%s",siga,sip->auth_nonce,sip->auth_cnonce,sigb);
  aaDigestQuickf(aa_DIGESTTYPE_Md5,NULL,sip->auth_response,"%s",bufa);
  aaStringAppendfLen(hed.buf,&hed.len,"Authorization: Digest username=\"%s\", realm=\"%s\", ",sip->user,TWILL_SIP_HOST);
  aaStringAppendfLen(hed.buf,&hed.len,"nonce=\"%s\", ",sip->auth_nonce);
  aaStringAppendfLen(hed.buf,&hed.len,"uri=\"sip:%s;transport=tcp\", ",TWILL_SIP_DOMAIN);
  aaStringAppendfLen(hed.buf,&hed.len,"response=\"%s\", ",sip->auth_response);
  aaStringAppendfLen(hed.buf,&hed.len,"cnonce=\"%s\", ",sip->auth_cnonce);
  aaStringAppendfLen(hed.buf,&hed.len,"opaque=\"%s\", ",sip->auth_opaque);
  aaStringAppendfLen(hed.buf,&hed.len,"qop=auth, ");
  aaStringAppendfLen(hed.buf,&hed.len,"algorithm=MD5, ");
  aaStringAppendfLen(hed.buf,&hed.len,"nc=00000001, ");
  aaStringAppendfLen(hed.buf,&hed.len,"\r\n");
  }
 aaStringAppendfLen(hed.buf,&hed.len,"Contact: <sip:%s@%s;transport=TCP>\r\n",sip->user,dot);
 aaStringAppendfLen(hed.buf,&hed.len,"Content-Length: %i\r\n",bod.len);
 aaStringAppendfLen(hed.buf,&hed.len,"\r\n");
 if(0)
  {
  aaDebugf("-----------------------------");
  if(hed.len) { aaDebugf("%s",hed.buf); }
  if(bod.len) { aaDebugf("%s",bod.buf); }
  aaDebugf("     ");
  }
 if(hed.len) { aaNetTcpCallWrite(sip->call.handle,hed.len,hed.buf); }
 if(bod.len) { aaNetTcpCallWrite(sip->call.handle,bod.len,bod.buf); }
 aaNetTcpCallStatus(sip->call.handle,&sip->call.status);
 if(sip->call.status.is_closed) aaDebugf("!!!!!!! line=%i closed",__LINE__);
 return RET_YES;
 }






 B sip_Invite                          (_sip*sip)
 {
 _str4k hed;
 _str4k bod;
 B bufa[_2K];
 B siga[_2K];
 B sigb[_2K];
 B dot[_1K];
 H pps,msp;
 //_textreader trd;
 //B str[_4K];

 if(sip==NULL) { return RET_MISSINGPARM; }
 if(sip->magic!=aaHPP(sipNew)) { return RET_NOTINITIALIZED; }
 hed.len=0; hed.buf[hed.len]=NULL_CHAR;
 bod.len=0; bod.buf[bod.len]=NULL_CHAR;
   aaStringAppendfLen(bod.buf,&bod.len,"v=0\r\n");
   aaStringAppendfLen(bod.buf,&bod.len,"o=151 9655 9655 IN IP4 %s\r\n",app.stunner.public_dot);
   aaStringAppendfLen(bod.buf,&bod.len,"s=-\r\n");
   aaStringAppendfLen(bod.buf,&bod.len,"c=IN IP4 %s\r\n",app.stunner.public_dot);
   aaStringAppendfLen(bod.buf,&bod.len,"t=0 0\r\n");
   //aaStringAppendfLen(bod.buf,&bod.len,"m=audio %i RTP/AVP 8 2 18\r\n",sip->udx[0].status.local_adr.port+0);
   if(sip->is_ulaw)
    {
    aaStringAppendfLen(bod.buf,&bod.len,"m=audio %i RTP/AVP 0 2 18 101\r\n",sip->udx[0].status.local_adr.port+0);
    aaStringAppendfLen(bod.buf,&bod.len,"a=rtpmap:0 PCMU/8000\r\n");
    aaStringAppendfLen(bod.buf,&bod.len,"a=rtpmap:2 G726-32/8000/1\r\n");
    aaStringAppendfLen(bod.buf,&bod.len,"a=rtpmap:18 G729/8000\r\n");
    }
   else
    {
    aaStringAppendfLen(bod.buf,&bod.len,"m=audio %i RTP/AVP 8 2 18 101\r\n",sip->udx[0].status.local_adr.port+0);
    aaStringAppendfLen(bod.buf,&bod.len,"a=rtpmap:8 PCMA/8000\r\n");
    aaStringAppendfLen(bod.buf,&bod.len,"a=rtpmap:2 G726-32/8000/1\r\n");
    aaStringAppendfLen(bod.buf,&bod.len,"a=rtpmap:18 G729/8000\r\n");
    }

  pps=(8000/VOIP_FRAME_SIZE);
  msp=(1000/pps);
  if(0) aaDebugf("sending invite vfs=%i pps=%i, msp=%i",VOIP_FRAME_SIZE,pps,msp);
  aaStringAppendfLen(bod.buf,&bod.len,"a=rtpmap:101 telephone-event/8000\r\n");
   aaStringAppendfLen(bod.buf,&bod.len,"a=fmtp:101 0-15\r\n");
 aaStringAppendfLen(bod.buf,&bod.len,"a=ptime:20\r\n");
  aaStringAppendfLen(bod.buf,&bod.len,"a=maxptime:80\r\n");
   aaStringAppendfLen(bod.buf,&bod.len,"a=sendrecv\r\n");

   aaStringAppendfLen(bod.buf,&bod.len,"a=rtcp:%i IN IP4 %s\r\n",sip->udx[0].status.local_adr.port,app.stunner.public_dot);
///fuckoff   aaStringAppendfLen(bod.buf,&bod.len,"a=rtcp:%i IN IP4 %s\r\n",sip->udx[1].status.local_adr.port,app.stunner.public_ip);
 aaStringCopy(dot,sip->call.status.local_dot);
 //aaStringFindChar(dot,0,&pos,':',YES,0,YES);
 aaStringAppendfLen(hed.buf,&hed.len,"INVITE sip:%s@%s;transport=tcp SIP/2.0\r\n",sip->invite,sip->domain);
 aaStringAppendfLen(hed.buf,&hed.len,"Via: SIP/2.0/TCP %s;branch=%u\r\n",dot,sip->my_branch);
 aaStringAppendfLen(hed.buf,&hed.len,"Max-Forwards: 70\r\n");
 aaStringAppendfLen(hed.buf,&hed.len,"From: <sip:%s@%s>\r\n",sip->user,sip->domain);
 aaStringAppendfLen(hed.buf,&hed.len,"To: <sip:%s@%s>\r\n",sip->invite,sip->domain);
 aaStringAppendfLen(hed.buf,&hed.len,"Call-ID: %s\r\n",sip->call_id);
 aaStringAppendfLen(hed.buf,&hed.len,"CSeq: %i INVITE\r\n",sip->cseq_counter);
 aaStringAppendfLen(hed.buf,&hed.len,"User-Agent: %s\r\n",sip->user_agent);
 aaStringAppendfLen(hed.buf,&hed.len,"Supported: outbound, path\r\n");
 #if 0
 aaTextReaderNew(&trd,0,hed.buf);
 for(trd.li=0;trd.li<trd.line_count;trd.li++)
  {
  aaTextReaderLineGet(&trd,trd.li,0,str);
  aaDebugf("%s",str);
  }
 aaTextReaderDelete(&trd);
 aaDebugf(" ");
 #endif

 if(sip->needs_auth)
  {
  aaStringRandomSet(sip->auth_cnonce,32,0,0,1,1);
  aaStringCopyf(bufa,"%s:%s:%s",sip->user,TWILL_SIP_HOST,sip->pass);
  aaDigestQuickf(aa_DIGESTTYPE_Md5,NULL,siga,"%s",bufa);
  aaStringCopyf(bufa,"INVITE:sip:%s;transport=tcp",TWILL_SIP_DOMAIN);
  aaDigestQuickf(aa_DIGESTTYPE_Md5,NULL,sigb,"%s",bufa);
  aaStringCopyf(bufa,"%s:%s:00000001:%s:auth:%s",siga,sip->auth_nonce,sip->auth_cnonce,sigb);
  aaDigestQuickf(aa_DIGESTTYPE_Md5,NULL,sip->auth_response,"%s",bufa);
  aaStringAppendfLen(hed.buf,&hed.len,"Authorization: Digest username=\"%s\", realm=\"%s\", ",sip->user,TWILL_SIP_HOST);
  aaStringAppendfLen(hed.buf,&hed.len,"nonce=\"%s\", ",sip->auth_nonce);
  aaStringAppendfLen(hed.buf,&hed.len,"uri=\"sip:%s;transport=tcp\", ",TWILL_SIP_DOMAIN);
  aaStringAppendfLen(hed.buf,&hed.len,"response=\"%s\", ",sip->auth_response);
  aaStringAppendfLen(hed.buf,&hed.len,"cnonce=\"%s\", ",sip->auth_cnonce);
  aaStringAppendfLen(hed.buf,&hed.len,"opaque=\"%s\", ",sip->auth_opaque);
  aaStringAppendfLen(hed.buf,&hed.len,"qop=auth, ");
  aaStringAppendfLen(hed.buf,&hed.len,"algorithm=MD5, ");
  aaStringAppendfLen(hed.buf,&hed.len,"nc=00000001, ");
  aaStringAppendfLen(hed.buf,&hed.len,"\r\n");
  }
 aaStringAppendfLen(hed.buf,&hed.len,"Contact: <sip:%s@%s;transport=TCP>\r\n",sip->user,dot);
 aaStringAppendfLen(hed.buf,&hed.len,"Content-Length: %i\r\n",bod.len);
 aaStringAppendfLen(hed.buf,&hed.len,"\r\n");
 if(0)
  {
  aaDebugf("\r\n-----------------------------");
  if(hed.len) { aaDebugf("\r\n%s",hed.buf); }
  if(bod.len) { aaDebugf("\r\n%s",bod.buf); }
  aaDebugf("\r\n     ");
  }
 if(hed.len) { aaNetTcpCallWrite(sip->call.handle,hed.len,hed.buf); }
 if(bod.len) { aaNetTcpCallWrite(sip->call.handle,bod.len,bod.buf); }
 aaNetTcpCallStatus(sip->call.handle,&sip->call.status);
 if(sip->call.status.is_closed) aaDebugf("!!!!!!! line=%i closed",__LINE__);
 return RET_YES;
 }





 B sip_Ack                             (_sip*sip)
 {
 _str4k hed;
 _str4k bod;
 B dot[_1K];
 //_textreader trd;
// B str[_4K];

 if(sip==NULL) { return RET_MISSINGPARM; }
 if(sip->magic!=aaHPP(sipNew)) { return RET_NOTINITIALIZED; }
 hed.len=0; hed.buf[hed.len]=NULL_CHAR;
 bod.len=0; bod.buf[bod.len]=NULL_CHAR;
 aaStringCopy(dot,sip->call.status.local_dot);
 aaStringAppendfLen(hed.buf,&hed.len,"ACK %s SIP/2.0\r\n",sip->ok_contact);
 aaStringAppendfLen(hed.buf,&hed.len,"Via: %s\r\n",sip->ok_via);
 aaStringAppendfLen(hed.buf,&hed.len,"Max-Forwards: 70\r\n");
 aaStringAppendfLen(hed.buf,&hed.len,"From: <sip:%s@%s>\r\n",sip->user,sip->domain);
 aaStringAppendfLen(hed.buf,&hed.len,"To: %s\r\n",sip->ok_to);
 aaStringAppendfLen(hed.buf,&hed.len,"Call-ID: %s\r\n",sip->call_id);
 aaStringAppendfLen(hed.buf,&hed.len,"CSeq: %i ACK\r\n",sip->cseq_counter);
 aaStringAppendfLen(hed.buf,&hed.len,"User-Agent: %s\r\n",sip->user_agent);
 aaStringAppendfLen(hed.buf,&hed.len,"Content-Length: %i\r\n",bod.len);
 aaStringAppendfLen(hed.buf,&hed.len,"\r\n");
 #if 0
 aaTextReaderNew(&trd,0,hed.buf);
 for(trd.li=0;trd.li<trd.line_count;trd.li++)
  {
  aaTextReaderLineGet(&trd,trd.li,0,str);
  aaDebugf("%s",str);
  }
 aaTextReaderDelete(&trd);
 aaDebugf(" ");
 #endif
 if(hed.len) { aaNetTcpCallWrite(sip->call.handle,hed.len,hed.buf); }
 if(bod.len) { aaNetTcpCallWrite(sip->call.handle,bod.len,bod.buf); }
 aaNetTcpCallStatus(sip->call.handle,&sip->call.status);
 if(sip->call.status.is_closed) aaDebugf("!!!!!!! line=%i closed",__LINE__);
 return RET_YES;
 }



/*
 B sip_Bye                             (_sip*sip)
 {
 _str4k hed;
 _str4k bod;
 B dot[_1K];

 if(sip==NULL) { return RET_MISSINGPARM; }
 if(sip->magic!=aaHPP(sipNew)) { return RET_NOTINITIALIZED; }

 hed.len=0; hed.buf[hed.len]=NULL_CHAR;
 bod.len=0; bod.buf[bod.len]=NULL_CHAR;
 aaStringCopy(dot,sip->call.status.local_dot);

 //aaStringAppendfLen(hed.buf,&hed.len,"BYE %s SIP/2.0\r\n",sip->invite);
 //aaStringAppendfLen(hed.buf,&hed.len,"Via: %s\r\n",sip->ok_via);
 aaStringAppendfLen(hed.buf,&hed.len,"BYE sip:%s@%s;transport=tcp SIP/2.0\r\n",sip->invite,sip->domain);
 aaStringAppendfLen(hed.buf,&hed.len,"Via: SIP/2.0/TCP %s;branch=%u\r\n",dot,sip->my_branch);
 aaStringAppendfLen(hed.buf,&hed.len,"Max-Forwards: 70\r\n");
 //aaStringAppendfLen(hed.buf,&hed.len,"From: <sip:%s@%s>\r\n",sip->user,sip->domain);
 //aaStringAppendfLen(hed.buf,&hed.len,"To: %s\r\n",sip->ok_to);
 aaStringAppendfLen(hed.buf,&hed.len,"From: <sip:%s@%s>\r\n",sip->user,sip->domain);
 aaStringAppendfLen(hed.buf,&hed.len,"To: <sip:%s@%s>\r\n",sip->invite,sip->domain);
 aaStringAppendfLen(hed.buf,&hed.len,"Call-ID: %s\r\n",sip->call_id);
 aaStringAppendfLen(hed.buf,&hed.len,"CSeq: %i BYE\r\n",sip->cseq_counter);
 aaStringAppendfLen(hed.buf,&hed.len,"User-Agent: %s\r\n",sip->user_agent);
 aaStringAppendfLen(hed.buf,&hed.len,"Content-Length: %i\r\n",bod.len);
 aaStringAppendfLen(hed.buf,&hed.len,"\r\n");
 if(hed.len) { aaNetTcpCallWrite(sip->call.handle,hed.len,hed.buf); }
 if(bod.len) { aaNetTcpCallWrite(sip->call.handle,bod.len,bod.buf); }
 aaNetTcpCallStatus(sip->call.handle,&sip->call.status);
 if(sip->call.status.is_closed) aaDebugf("!!!!!!! line=%i closed",__LINE__);
 //aaDebugf("a)=%s",sip->call_id);
 //aaDebugf("b)=%s",sip->call_id_ex);
 return RET_YES;
 }


*/


 B sipNew                              (_sip*sip,B useulaw,VP host,W port)
 {
 B ret;
 H p,han,ip,ok,go,u;
 B txt[_1K];
 B dot[_1K];

 if(sip==NULL) { return RET_MISSINGPARM; }
 aaMemoryFill(sip,sizeof(_sip),0);
 sip->magic=aaHPP(sipNew);
 sip->stage=0;
 useulaw&=1;
 sip->is_ulaw=useulaw;
 aaStringCopyf(sip->server_host,"%s",host);
 sip->server_port=port;
 sip->my_branch=aaMathRand32(0x10000000,0xffffffff);
 sip->cseq_counter=1;
 aaStringRandomSet(sip->call_id,aaMathRand32(16,24),1,0,1,1);
 aaStringAppendf(sip->call_id,"@whoknows");
 aaStringCopyf(sip->user_agent,TWILL_SIP_USER_AGENT);
 sip->stage=100;
 //ip=app.my_public_ip;
 aaNetSourceIpGet(&ip,0);
 ip=0;
 aaNetIpToString(ip,dot);
 if(0) aaDebugf("local=%s",dot);

 for(u=0;u<1;u++)
  {
  ok=NO;
  go=0;
  while(1)
   {
   go++;
   if(go>=1000) { break; }
   p=aaMathRand32(6000,8000);
   if((ret=aaNetIsPortAvailable(ip,p,YES))!=YES) { aaDebugf("a %s %i",arets,p); continue; }
   if((ret=aaNetUdpCreate(&han,ip,p))!=YES)      { aaDebugf("b %s %i",arets,p); continue; }
   ///aaDebugf("udp %i",p);
   ok=YES;
   break;
   }
  if(ok==NO) oof;
  sip->udx[u].handle=han;
  ///changed aaNetUdpPktDirectSet(sip->udx[u].handle,YES);
  aaNetUdpPktDirectSet(sip->udx[u].handle,1);//YES);
  aaNetUdpStatus(sip->udx[u].handle,&sip->udx[u].status);
  aaNetAdrToString(&sip->udx[u].status.local_adr,txt);
  if(0) aaDebugf("udx[%i]=%s",u,txt);
  }
 return RET_YES;
 }




 B sipDelete                           (_sip*sip)
 {
 if(sip==NULL) { return RET_MISSINGPARM; }
 if(sip->magic!=aaHPP(sipNew)) { return RET_NOTINITIALIZED; }
 //if(sip->rcve_queue.handle!=0) { aaQueDestroy(sip->rcve_queue.handle); }
 if(sip->call.handle!=0) { aaNetTcpCallDestroy(sip->call.handle); }
 if(sip->udx[0].handle!=0) { aaNetUdpDestroy(sip->udx[0].handle); }
 aaMemoryFill(sip,sizeof(_sip),0);
 //aaDebugf("SIP DELETE");
 return RET_YES;
 }







 B sipLineRead                         (_sip*sip,H line,HP bytes,VP buf)
 {
 H off,len;

 if(sip==NULL) { return RET_MISSINGPARM; }
 if(sip->magic!=aaHPP(sipNew)) { return RET_NOTINITIALIZED; }
 if(bytes) { *bytes=0; }
 if(buf)  { aaStringNull(buf); }
 if(sip->is_msg_ready!=YES) { return RET_NOTREADY; }
 if(line>=sip->msg_lines) { return RET_BOUNDS; }
 off=sip->msg_offlen[line].off;
 len=sip->msg_offlen[line].len;
 if(bytes) { *bytes=len; }
 if(buf)  { aaStringNCopy(buf,&sip->msg_buffer[off],len,YES); }
 if(0) { aaDebugf("%s",buf); }
 return RET_YES;
 }





 B sipYield                            (_sip*sip,H ita)
 {
 B ret;
 H li,u;
 _str8k str;
 _sipheader siphed;

 if(sip==NULL) { return RET_MISSINGPARM; }
 if(sip->magic!=aaHPP(sipNew)) { return RET_NOTINITIALIZED; }
 if(ita==0) { ita=4; }
 while(ita--)
  {
  if(sip->stage>=100&&sip->call.handle!=0)
   {
   aaNetTcpCallStatus(sip->call.handle,&sip->call.status);
   if(sip->call.status.is_closed)
    {
    aaDebugf("!!!!!!! line=%i closed %i sip->stage=%i",__LINE__,sip->call.status.rcve_bytes,sip->stage);
    }
   }
  for(u=0;u<1;u++)
   {
   if(sip->udx[u].handle!=0)
    {
    aaNetUdpStatus(sip->udx[u].handle,&sip->udx[u].status);
    }
   }
  switch(sip->stage)
   {
   case 0:
   break;

   case 100:
   if((ret=aaNetTcpCallCreate(&sip->call.handle,0,0,sip->server_host,0,sip->server_port,0))!=YES) { oops; }
   //aaDebugf("sip create tcp call handle=%i",sip->call.handle);
   sip->stage=110;
   break;


   case 110:
   if(sip->call.status.is_connected!=YES) { break; }
   if(sip->call.status.is_ready!=YES) { break; }
   //aaDebugf("sip tcp call ready");
   sip->stage=120;
   sip->stage=115;
   break;


   case 115:
   if(0) aaDebugf("sip->stage=%i about to sip_invite",sip->stage);
   sip_Invite(sip);
   sip->reader_stage=0;
   sip->is_msg_ready=NO;
   sip->stage=180;
   break;


   case 120:
   sip_Register(sip);
   sip->reader_stage=0;
   sip->is_msg_ready=NO;
   sip->stage=130;
   break;



   case 130:
   sip_Reader(sip,2);
   if(sip->is_msg_ready!=YES) { break; }
   //aaDebugf("130 msg ready");
   sip->stage=140;
   break;


   case 140:
   for(li=0;li<sip->msg_lines;li++)
    {
    if((ret=sipLineRead(sip,li,&str.len,str.buf))!=YES) { oops; break; }
    if(0) { aaDebugf("%-4i/%-4i %-1i %-4i %s",li,sip->msg_lines,sip->msg_type[li],str.len,str.buf); }
    if(sip->msg_type[li]==2)
     {
     if((ret=aaNetSipHeaderReadFromString(&siphed,str.len,str.buf))!=YES) { oops; }
     if(aaStringICompare(siphed.field,"via",0)==YES)      {      }
     }
    }
   sip->stage=145;
   break;




   case 145:
   if(sip->res_code==407)
    {
    sip->cseq_counter++;
    sip_Register(sip);
    sip->reader_stage=0;
    sip->is_msg_ready=NO;
    sip->stage=150;
    break;
    }
   sip->stage=147;
   break;


   case 150:
   sip_Reader(sip,2);
   if(sip->is_msg_ready!=YES) { break; }
   //aaDebugf("150 msg ready");
   sip->stage=160;
   break;



   case 160:
   for(li=0;li<sip->msg_lines;li++)
    {
    if((ret=sipLineRead(sip,li,&str.len,str.buf))!=YES) { oops; break; }
    if(0) { aaDebugf("%-4i/%-4i %-1i %-4i %s",li,sip->msg_lines,sip->msg_type[li],str.len,str.buf); }
    if(sip->msg_type[li]==2)
     {
     if((ret=aaNetSipHeaderReadFromString(&siphed,str.len,str.buf))!=YES) { oops; }
     if(aaStringICompare(siphed.field,"via",0)==YES)      {      }
     }
    }
   sip->stage=165;
   break;



   case 165:
   if(sip->res_code==200)
    {
    if(0) aaDebugf("sip->stage=%i about to sip_invite",sip->stage);
    sip_Invite(sip);
    //aaDebugf("165 sent invite");
    sip->reader_stage=0;
    sip->is_msg_ready=NO;
    sip->stage=180;
    break;
    }
   break;



   case 180:
   sip_Reader(sip,2);
   if(sip->is_msg_ready!=YES) { break; }
   //aaDebugf("180 msg ready");
   sip->stage=190;
   break;



   case 190:
   for(li=0;li<sip->msg_lines;li++)
    {
    if((ret=sipLineRead(sip,li,&str.len,str.buf))!=YES) { oops; break; }
    if(0) { aaDebugf("%-4i/%-4i %-1i %-4i %s",li,sip->msg_lines,sip->msg_type[li],str.len,str.buf); }
    if(sip->msg_type[li]==2)
     {
     if((ret=aaNetSipHeaderReadFromString(&siphed,str.len,str.buf))!=YES) { oops; }
     if(aaStringICompare(siphed.field,"via",0)==YES)      {      }
     }
    }
   sip->stage=195;
   break;




   case 195:
   sip->reader_stage=0;
   sip->is_msg_ready=NO;
   sip->stage=200;
   break;



   case 200:
   sip_Reader(sip,2);
   if(sip->is_msg_ready!=YES) { break; }
   //aaDebugf("200 msg ready");
   sip->stage=210;
   break;



   case 210:
   for(li=0;li<sip->msg_lines;li++)
    {
    if((ret=sipLineRead(sip,li,&str.len,str.buf))!=YES) { oops; break; }
    if(0) { aaDebugf("%-4i/%-4i %-1i %-4i %s",li,sip->msg_lines,sip->msg_type[li],str.len,str.buf); }
    if(sip->msg_type[li]==2)
     {
     if((ret=aaNetSipHeaderReadFromString(&siphed,str.len,str.buf))!=YES) { oops; }
     if(aaStringICompare(siphed.field,"via",0)==YES)      {      }
     }
    }
   sip->stage=220;
   break;




   case 220:
   if(sip->res_code==407)
    {
    sip->cseq_counter++;
    if(0) aaDebugf("sip->stage=%i about to sip_invite",sip->stage);
    sip_Invite(sip);
    sip->reader_stage=0;
    sip->is_msg_ready=NO;
    if(0) aaDebugf("sip->stage=%i about to go to stage=230",sip->stage);
    sip->stage=230;
    break;
    }
   break;



   case 230:
   sip_Reader(sip,2);
   if(sip->is_msg_ready!=YES) { break; }
   if(0) aaDebugf("sip->stage=%i is_msg_ready",sip->stage);
   sip->stage=240;
   break;



   case 240:
   for(li=0;li<sip->msg_lines;li++)
    {
    if((ret=sipLineRead(sip,li,&str.len,str.buf))!=YES) { oops; break; }
    if(sip->is_ready) { aaDebugf("%-4i/%-4i %-1i %-4i %s",li,sip->msg_lines,sip->msg_type[li],str.len,str.buf); }
    if(sip->msg_type[li]==2)
     {
     if((ret=aaNetSipHeaderReadFromString(&siphed,str.len,str.buf))!=YES) { oops; }
     if(sip->res_code==200)
      {
      if(aaStringICompare(siphed.field,"to",0)==YES)  { aaStringCopyf(sip->ok_to,"%s",siphed.data);  }
      if(aaStringICompare(siphed.field,"via",0)==YES) { aaStringCopyf(sip->ok_via,"%s",siphed.data); }
      if(aaStringICompare(siphed.field,"contact",0)==YES)
       {
       aaStringCopyf(sip->ok_contact,"%s",siphed.data);
       aaStringContract(sip->ok_contact,0,1);
       }
      }
     }
    }
   sip->stage=250;
   break;


   case 250:
   if(0) aaDebugf("** sip->stage=%i res_code=%i about to sip_ack",sip->stage,sip->res_code);
   if(sip->res_code==200)
    {
    aaDebugf("sip ready");
    sip->is_ready=YES;
    sip_Ack(sip);
    }
   sip->reader_stage=0;
   sip->is_msg_ready=NO;
   sip->res_code=0;
   if(0) aaDebugf("sip->state=%i, about to sip->stage=230",sip->stage);
   sip->stage=230;
   break;
   }
  }
 return RET_YES;
 }


/*-----------------------------------------------------------------------*/



 B phoneNew                            (_phone*phone,B isulaw,VP fmt,...)
 {
 aaVargsf8K(fmt);
 if(phone==NULL) { return RET_MISSINGPARM; }
 aaMemoryFill(phone,sizeof(_phone),0);
 phone->magic=aaHPP(phoneNew);

 aaStringCopyf(phone->numb,"%s",str8k.buf);
 aaStringCopyf(phone->dest,"%s",str8k.buf);
 aaQueCreate(&phone->i_que.handle);
 aaQueStatus(phone->i_que.handle,&phone->i_que.status);
 aaQueCreate(&phone->o_que.handle);
 aaQueStatus(phone->o_que.handle,&phone->o_que.status);
 aaQueCreate(&phone->dtmf_i_que.handle);
 aaQueStatus(phone->dtmf_i_que.handle,&phone->dtmf_i_que.status);
 aaQueCreate(&phone->dtmf_o_que.handle);
 aaQueStatus(phone->dtmf_o_que.handle,&phone->dtmf_o_que.status);
 isulaw&=1;
 phone->is_ulaw=isulaw;
 phone->initial_seq_in=-1;
 phone->last_seq_in=-1;
 phone->initial_seq_out=-1;
 phone->next_seq_out=-1;
 phone->ssrc_in=-1;
 phone->ssrc_out=aaMathRand32(1,0xdeeadeea);
 phone->total_chunks_out=0;
 phone->total_chunks_in=0;
 phone->know_ssrc_out=YES;
 return RET_YES;
 }





 B phoneDelete                         (_phone*phone)
 {
 if(phone==NULL) { return RET_MISSINGPARM; }
 if(phone->magic!=aaHPP(phoneNew)) { return RET_NOTINITIALIZED; }
 if(phone->i_que.handle!=0)   {  aaQueDestroy(phone->i_que.handle);   phone->i_que.handle=0;  }
 if(phone->o_que.handle!=0)   {  aaQueDestroy(phone->o_que.handle);   phone->o_que.handle=0;  }
 if(phone->dtmf_i_que.handle!=0)   {  aaQueDestroy(phone->dtmf_i_que.handle);   phone->dtmf_i_que.handle=0;  }
 if(phone->dtmf_o_que.handle!=0)   {  aaQueDestroy(phone->dtmf_o_que.handle);   phone->dtmf_o_que.handle=0;  }
 if(phone->sip.magic!=0)  {  sipDelete(&phone->sip);  }
 aaMemoryFill(phone,sizeof(_phone),0);
 return RET_YES;
 }





 B phoneDtmfRead                       (_phone*phone,BP tone)
 {
 B ret,val;
 if(phone==NULL) { return RET_MISSINGPARM; }
 if(phone->magic!=aaHPP(phoneNew)) { return RET_NOTINITIALIZED; }
 if((ret=aaQueRead(phone->dtmf_i_que.handle,1,&val))!=YES) { return ret; }
 *tone=val;
 aaQueStatus(phone->dtmf_i_que.handle,&phone->dtmf_i_que.status);
 return RET_YES;
 }





 B phoneDtmfWrite                      (_phone*phone,B tone)
 {
 if(phone==NULL) { return RET_MISSINGPARM; }
 if(phone->magic!=aaHPP(phoneNew)) { return RET_NOTINITIALIZED; }
 aaQueWrite(phone->dtmf_o_que.handle,1,&tone);
 aaQueStatus(phone->dtmf_o_que.handle,&phone->dtmf_o_que.status);
 return RET_YES;
 }





 B phoneIO                             (_phone*phone,B isw,B iso,H bytes,VP data)
 {
 B ret;
 H what;
 B silence[_64K];

 if(phone==NULL) { return RET_MISSINGPARM; }
 if(phone->magic!=aaHPP(phoneNew)) { return RET_NOTINITIALIZED; }
 if(phone->sip.is_ready!=YES) { return RET_NOTREADY; }
 if(isw>1) { aaDebugf("ll=%i",__LINE__); return RET_BADPARM; }
 if(iso>1) { aaDebugf("ll=%i",__LINE__); return RET_BADPARM; }
 aaQueStatus(phone->i_que.handle,&phone->i_que.status);
 aaQueStatus(phone->o_que.handle,&phone->o_que.status);
 what=(isw<<1)+iso;
 if(data==NULL) { aaMemoryFill(silence,sizeof(silence),0); }
 switch(what)
  {
  case 0: // read input
  if((ret=aaQueRead(phone->i_que.handle,bytes,data))!=YES)  {  return ret;   }
  if(0) aaDebugf("phoneIO read input");
  break;

  case 1: // read output
  if((ret=aaQueRead(phone->o_que.handle,bytes,data))!=YES)
   {
   //aaDebugf("ll=%i b=%i %s ob=%i iq=%i",__LINE__,bytes,arets,phone->o_que.status.bytes,phone->i_que.status.bytes);
   return ret;
   }
  if(0) aaDebugf("phoneIO read output bytes=%i",bytes);
  break;

  case 2: // write input
  if((ret=aaQueWrite(phone->i_que.handle,bytes,(data==NULL)?silence:data))!=YES) {  oops; }
  if(0) aaDebugf("phoneIO write input");
  break;

  case 3: // write output
  if((ret=aaQueWrite(phone->o_que.handle,bytes,(data==NULL)?silence:data))!=YES) {  oops; }
  if(0) aaDebugf("phoneIO write output bytes=%i",bytes);
  break;
  }
 aaQueStatus(phone->i_que.handle,&phone->i_que.status);
 aaQueStatus(phone->o_que.handle,&phone->o_que.status);
 return RET_YES;
 }





 B phoneYieldRead                      (_phone*phone)
 {
 B ret;
 _udppkt pkt;
 _rtpheader*rth;
 I samps[14000];
 //I samb[14000];
 H vol,dur,i,me,paylen;
 //H osamples;
 B old_dot[129];
 B new_dot[129];
 BP bp;
 N seq_dif;
 B str[_4K];
 //G should_be,mdi;

 #if 0
 should_be=(phone->ticker_time)/(1000000LL/50LL);
 mdi=(G)phone->total_chunks_in-(should_be+0);
 if(mdi>0&&0)//(G)phone->total_chunks_in>(should_be+1))
  {
  //phoneIO(phone,PHONE_W_INPUT,0,0);
  aaDebugf("R is=%I64d should_be=%I64d  skips=%i  mdi=%I64d",(G)phone->total_chunks_in,should_be,phone->bskips,mdi);
  phone->bskips++;
  //phone->total_chunks_in++;
  return RET_YES;
  }
 #endif

 if((ret=aaNetUdpPktRead(phone->sip.udx[0].handle,&pkt))!=YES) { return ret; }
 aaNetUdpStatus(phone->sip.udx[0].handle,&phone->sip.udx[0].status);
 //aaDebugf("yield read pkt read %i",pkt.data_bytes);

 if(phone->sip.exp_rem_ip!=0&&pkt.address.ip!=phone->sip.exp_rem_ip)
  {
  return RET_NO;
  }
 if(phone->last_adr_in.ip!=0&&phone->last_adr_in.ip!=pkt.address.ip)
  {
  aaNetIpToString(phone->last_adr_in.ip,old_dot);
  aaNetIpToString(pkt.address.ip,new_dot);
  return RET_NO;
  }
 if(phone->last_adr_in.port==0)
  {
  phone->last_adr_in.port=pkt.address.port;
  }
 if(phone->last_adr_in.port!=0&&phone->last_adr_in.port!=pkt.address.port)
  {
  return RET_NO;
  }
 aaNetAdrCopy(&phone->last_adr_in,&pkt.address);
 rth=(_rtpheader*)&pkt.data[0];
 rth->timestamp=aaNumSwapDword(rth->timestamp);
 rth->seq=aaNumSwapWord(rth->seq);
 rth->pt&=127;

 if(rth->pt==0)  {  aaLawDecode(YES,&pkt.data[12],samps,1,1,VOIP_FRAME_SIZE);  }
 else
 if(rth->pt==8)  {  aaLawDecode(NO,&pkt.data[12],samps,1,1,VOIP_FRAME_SIZE);  }
 else
 if(rth->pt==101)
  {
  bp=(BP)&pkt.data[12];
  vol=bp[1];
  vol=aaBitClr(vol,7);
  vol=aaBitClr(vol,6);
  dur=*(WP)&bp[2];
  dur=aaNumSwapWord(dur);
  me=0;
  if(rth->m)            { me=aaBitSet(me,0); }
  if(aaBitGet(bp[1],7)) { me=aaBitSet(me,1); }
  i=bp[0];
  if(me==1||me==0)
   {
   if(phone->doogi[i]==0)
    {
    phone->doogi[i]=1;
    aaQueWrite(phone->dtmf_i_que.handle,1,&i);
    aaQueStatus(phone->dtmf_i_que.handle,&phone->dtmf_i_que.status);
    }
   }
  else
  if(me==2)
   {
   if(phone->doogi[i]==1)   {   phone->doogi[i]=0;    }
   }
  }
 else
  {
  oof;
  }
 if(phone->ssrc_in!=-1&&phone->ssrc_in!=(Z)rth->ssrc)
  {
  //aaDebugf(" CHANGES !!!!!!!!!!!!, initial was=%i  ssrc_in!=%i!=%i marjer=%i",phone->initial_seq_in,phone->ssrc_in,rth->ssrc,rth->m);
  if(rth->m) {  phone->initial_seq_in=-1;    }
  else       {  return RET_NO;   }
  }
 if(phone->initial_seq_in==-1&&rth->m)
  {
  //aaDebugf(" MARKER BIT and initial_seq_in not known, so we begin !!, seq=%i",rth->seq);
  phone->initial_seq_in=rth->seq;
  phone->ssrc_in=rth->ssrc;
  phone->last_seq_in=phone->initial_seq_in;
  phone->initial_timestamp_in=rth->timestamp;
  }
 if(phone->initial_seq_in==-1)
  {
  aaDebugf("initialseq still -1");
  return RET_NO;
  }
 seq_dif=rth->seq-phone->last_seq_in;
 if(aaNumAbs(seq_dif)>1)
  {
  aaDebugf("missing sequence  last_seq_in=%i  this_seq=%i  rq=%i xq=%i",phone->last_seq_in,rth->seq,phone->sip.udx[0].status.rcve_pkts_qued,phone->sip.udx[0].status.xmit_pkts_qued);
  //if(aaMathRand32(0,3)!=0)  return RET_NO;
  }
 else
 if(seq_dif==0)
  {
  aaDebugf("same sequence  last_seq_in=%i  this_seq=%i  rq=%i xq=%i",phone->last_seq_in,rth->seq,phone->sip.udx[0].status.rcve_pkts_qued,phone->sip.udx[0].status.xmit_pkts_qued);
  return RET_NO;
  }

 phone->total_chunks_in++;
 phone->last_seq_in=rth->seq;
 paylen=pkt.data_bytes-sizeof(_rtpheader);
 aaStringCopyf(str,"pay=%i seq=%i stamp=%i cc=%i x=%i p=%i pt=%i m=%i ssrc=%i",
       paylen,rth->seq,rth->timestamp,rth->cc,rth->x,rth->p,rth->pt,rth->m,rth->ssrc);

 switch(rth->pt)
  {
  case 0:
  aaDebugf("payload pcmu, %s",str);
  aaDebugf("rtpheader:");
  aaDebugfHexDump(sizeof(_rtpheader),&pkt.data[0]);
  aaDebugf("payload:");
  aaDebugfHexDump(paylen,&pkt.data[sizeof(_rtpheader)]);
  break;



  case 8:
  if(paylen!=(VOIP_FRAME_SIZE)) { oof; }
  if((ret=phoneIO(phone,PHONE_W_INPUT,VOIP_FRAME_SIZE*2,samps))!=YES)  {  aaDebugf("%s %s",__func__,arets); oops; }
  //aaDebugf("about to yieldwrite paylen=%i",paylen);
  //!!!!!!!!!!!!!!!!! fuck

  //if((ret=phoneIO(phone,PHONE_W_INPUT,VOIP_FRAME_SIZE*2,samps))!=YES)  {  aaDebugf("%s %s",__func__,arets); oops; }
//  if((ret=aaAudioConverterQuick(&am8000_16_1,VOIP_FRAME_SIZE*2,samps,1.0,&am16000_16_1,&osamples,samb))!=YES) { oops; }
//  if((ret=odeoWrite(&app.p_odeo,VOIP_FRAME_SIZE*2,samps))!=YES) { oops; }
     //aaDebugf(".... %i %i",160,osamples);
  //aaDebugf("have to send pkt 8 , %i",pkt.data_bytes);
  //dork if((ret=odeoWrite(&app.p_odeo,VOIP_FRAME_SIZE*2,samps))!=YES) { oops; }
  //!!!!!! if((ret=phoneIO(phone,PHONE_W_INPUT,VOIP_FRAME_SIZE*2,samps))!=YES)  {  aaDebugf("%s %s",__func__,arets); oops; }
  //if(1)  if((ret=phoneIO(phone,PHONE_W_INPUT,VOIP_FRAME_SIZE*2,samps))!=YES)  {  aaDebugf("%s %s",__func__,arets); oops; }
  //pkt.data[12]
     //if((ret=aaAudioConverterQuick(&am8000_16_1,VOIP_FRAME_SIZE,samps,1.0,&am16000_16_1,&osamples,samb))!=YES) { oops; }
     //if((ret=odeoWrite(&app.p_odeo,osamples,samb))!=YES) { oops; }
  //if((ret=odeoWrite(&app.p_odeo,VOIP_FRAME_SIZE,samps))!=YES) { oops; }
  break;

  case 101:
  aaDebugf("payload dtmf, %s",str);
  if(paylen!=4) { oof; }
  break;

  default:
  aaDebugf("payload unknown, %s",str);
  aaDebugf("rtpheader:");
  aaDebugfHexDump(sizeof(_rtpheader),&pkt.data[0]);
  aaDebugf("payload:");
  aaDebugfHexDump(paylen,&pkt.data[sizeof(_rtpheader)]);
  break;
  }

 return RET_YES;
 }






 B phoneYieldWrite                     (_phone*phone)
 {
 B ret;
 B ret0;
 _udppkt pkt;
 _rtpheader*rth;
 H samples,timestamp;//,osamples;
 I samps[14000];
 //I samb[14000];
 B cbuf[14000];
 B tone;
 _dtmfheader dtp;

 #if 0
 should_be=(phone->ticker_time)/(1000000LL/50LL);
 blocks_qued=(G)phone->o_que.status.bytes;
 blocks_qued/=(VOIP_FRAME_SIZE*2LL);
 max_be=(G)phone->o_que.status.total_bytes_written;
 max_be/=(VOIP_FRAME_SIZE*2LL);
 //mdi=(G)phone->total_chunks_out-(should_be+0);
 mdi=(G)phone->total_chunks_out-(should_be+0);
 //if((G)phone->total_chunks_out>(should_be+0))
 if(mdi>5&&0)
  {
  aaDebugf("W is=%I64d should_be=%I64d skips=%i  mdi=%I64d",(G)phone->total_chunks_out,should_be,phone->askips,mdi);
  phone->askips++;
  //phone->total_chunks_out++;
  aaDebugf("calling io w_output");
  phoneIO(phone,PHONE_W_OUTPUT,0,0);
  //phoneIO(phone,PHONE_W_OUTPUT,0,0);
  return RET_YES;
  }
 #endif



 samples=VOIP_FRAME_SIZE;
 ret0=phoneIO(phone,PHONE_R_OUTPUT,samples*2,samps);
 #if 0
 if(ret0!=YES)
  {
  aaQueStatus(phone->dtmf_o_que.handle,&phone->dtmf_o_que.status);
  if(phone->dtmf_o_que.status.bytes==0)  {  return ret;   }
  if((ret=aaQueRead(phone->dtmf_o_que.handle,1,&tone))!=YES) { oops; }
  aaQueStatus(phone->dtmf_o_que.handle,&phone->dtmf_o_que.status);
  rth=(_rtpheader*)&pkt.data[0];
  rth->cc=0;
  rth->x=0;
  rth->p=0;
  rth->version=2;
  rth->pt=101;
  rth->m=1;
  timestamp=(H)((phone->total_chunks_out+0)*(samples));
  rth->timestamp=aaNumSwapDword(timestamp);
  rth->seq=aaNumSwapWord((phone->next_seq_out+0));
  rth->pt&=127;
  rth->ssrc=phone->ssrc_out;
  dtp.event_id=tone;
  dtp.reserved=0;
  dtp.end_bit=0;
  dtp.volume=50;
  dtp.unused=0;
  dtp.duration=10;
  aaMemoryCopy(&pkt.data[12],4,&dtp);
  aaNetAdrCopy(&pkt.address,&phone->last_adr_in);
  pkt.data_bytes=12+4;
  if((ret=aaNetUdpPktWrite(phone->sip.udx[0].handle,&pkt))!=YES) { oops; }
  aaNetUdpStatus(phone->sip.udx[0].handle,&phone->sip.udx[0].status);
  aaDebugf("single dtmf tone %i",tone);
  phone->next_seq_out++;
  phone->total_chunks_out++;
  return RET_YES;
  }
#endif



// if((ret=odeoWrite(&app.p_odeo,samples*1,samps))!=YES) { oops; }
   //if((ret=odeoWrite(&app.p_odeo,samples,samps))!=YES) { oops; }
//  if((ret=aaAudioConverterQuick(&am8000_16_1,samples*2,samps,1.0,&am16000_16_1,&osamples,samb))!=YES) { oops; }
//  if((ret=odeoWrite(&app.p_odeo,osamples*1,amb))!=YES) { oops; }
   //if((ret=aaAudioConverterQuick(&am8000_16_1,VOIP_FRAME_SIZE,samps,1.0,&am16000_16_1,&osamples,samb))!=YES) { oops; }
//   if((ret=odeoWrite(&app.p_odeo,osamples,samb))!=YES) { oops; }


 if(ret0!=YES)
  {
 do_dtmf:
  aaQueStatus(phone->dtmf_o_que.handle,&phone->dtmf_o_que.status);
  if(phone->dtmf_o_que.status.bytes>0)
   {
   if((ret=aaQueRead(phone->dtmf_o_que.handle,1,&tone))!=YES) { oops; }
   aaQueStatus(phone->dtmf_o_que.handle,&phone->dtmf_o_que.status);
   rth=(_rtpheader*)&pkt.data[0];
   rth->cc=0;
   rth->x=0;
   rth->p=0;
   rth->version=2;
   rth->pt=101;
   rth->m=1;
   timestamp=(H)((phone->total_chunks_out+0)*(samples));
   rth->timestamp=aaNumSwapDword(timestamp);
   rth->seq=aaNumSwapWord((phone->next_seq_out+0));
   rth->pt&=127;
   rth->ssrc=phone->ssrc_out;
   dtp.event_id=tone;
   dtp.reserved=0;
   dtp.end_bit=0;
   dtp.volume=50;
   dtp.unused=0;
   dtp.duration=10;
   aaMemoryCopy(&pkt.data[12],4,&dtp);
   aaNetAdrCopy(&pkt.address,&phone->last_adr_in);
   pkt.data_bytes=12+4;
   if((ret=aaNetUdpPktWrite(phone->sip.udx[0].handle,&pkt))!=YES) { oops; }
   aaNetUdpStatus(phone->sip.udx[0].handle,&phone->sip.udx[0].status);
   aaDebugf("dtmf tone %i",tone);
   }
 do_seq:
  phone->next_seq_out++;
  phone->total_chunks_out++;
  ///phone->last_ms_out=aaMsRunning();
  return RET_YES;
  }
 //aaDebugf("encoding %i samples pkt=%i",samples,pkt.data_bytes);
 aaLawEncode(phone->sip.is_ulaw,samps,cbuf,1,1,samples);
 //if((ret=odeoWrite(&app.p_odeo,samples,samps))!=YES) { oops; }

 rth=(_rtpheader*)&pkt.data[0];
 rth->cc=0;
 rth->x=0;
 rth->p=0;
 rth->version=2;
 if(phone->sip.is_ulaw)  {  rth->pt=0;  }
 else                    {  rth->pt=8;  }
 rth->m=0;
 if(phone->total_chunks_out==0)   {   rth->m=1;     }
 timestamp=(H)(phone->total_chunks_out*(samples));
 rth->timestamp=aaNumSwapDword(timestamp);
 rth->seq=aaNumSwapWord(phone->next_seq_out);
 rth->pt&=127;
 rth->ssrc=phone->ssrc_out;
 aaMemoryCopy(&pkt.data[12],samples,cbuf);
 aaNetAdrCopy(&pkt.address,&phone->last_adr_in);
 pkt.data_bytes=12+samples;
 if((ret=aaNetUdpPktWrite(phone->sip.udx[0].handle,&pkt))!=YES) { oops; }
 aaNetUdpStatus(phone->sip.udx[0].handle,&phone->sip.udx[0].status);
 aaQueStatus(phone->dtmf_o_que.handle,&phone->dtmf_o_que.status);

  //if((ret=odeoWrite(&app.p_odeo,samples,cbuf))!=YES) { oops; }
// if((ret=aaAudioConverterQuick(&am8000_16_1,samples,samps,1.0,&am16000_16_1,&osamples,samb))!=YES) { oops; }
// if((ret=odeoWrite(&app.p_odeo,osamples,samb))!=YES) { oops; }
//   if((ret=odeoWrite(&app.p_odeo,samples*2,samps))!=YES) { oops; }

 if(phone->dtmf_o_que.status.bytes>0) { goto do_dtmf;  }
 goto do_seq;
 }








 B phoneYield                          (_phone*phone,H ita)
 {
 H j;
 if(phone==NULL) { return RET_MISSINGPARM; }
 if(phone->magic!=aaHPP(phoneNew)) { return RET_NOTINITIALIZED; }
 if(ita==0) { ita=1; }
 while(ita--)
  {
  if(phone->sip.magic!=0)   {   sipYield(&phone->sip,10);   }

  switch(phone->stage)
   {
   case 0:
   phone->stage=100;
   break;

   case 100:
   sipNew(&phone->sip,phone->is_ulaw,TWILL_SIP_DOMAIN,5060);
   aaStringCopyf(phone->sip.user,TWILL_SIP_USER);
   aaStringCopyf(phone->sip.pass,TWILL_SIP_PASS);
   aaStringCopyf(phone->sip.domain,TWILL_SIP_DOMAIN);
   aaStringCopyf(phone->sip.invite,"%s",phone->dest);
   ///aaDebugf("calling %s (%s) [%s]",phone->numb,phone->dest,phone->name);
   phone->stage=150;
   break;


   case 150:
   if(phone->sip.is_ready!=YES) { break; }
   aaTimerProfilerGet(&phone->ticker_base);
   aaTimerProfilerElapsed(phone->ticker_base,0,&phone->ticker_time,0,0);
   phone->last_adr_in.ip=phone->sip.exp_rem_ip;
   phone->stage=200;
   break;


   case 200:
   for(j=0;j<1;j++)
    {
    aaNetUdpStatus(phone->sip.udx[0].handle,&phone->sip.udx[0].status);
    aaTimerProfilerElapsed(phone->ticker_base,0,&phone->ticker_time,0,0);
    phoneYieldRead(phone);
    phoneYieldWrite(phone);
    aaNetUdpStatus(phone->sip.udx[0].handle,&phone->sip.udx[0].status);
    aaTimerProfilerElapsed(phone->ticker_base,0,&phone->ticker_time,0,0);
    }
   break;
   }
  }
 return RET_YES;
 }




/*-----------------------------------------------------------------------*/


 D swapDouble                          (D val)
 {
 D retVal;
 BP p_val=(BP)&val;
 BP p_ret=(BP)&retVal;
 p_ret[0]=p_val[7];
 p_ret[1]=p_val[6];
 p_ret[2]=p_val[5];
 p_ret[3]=p_val[4];
 p_ret[4]=p_val[3];
 p_ret[5]=p_val[2];
 p_ret[6]=p_val[1];
 p_ret[7]=p_val[0];
 return retVal;
 }




 G swap64                              (G val)
 {
 return ((val&0xFF00000000000000ULL)>>56)|((val&0x00FF000000000000ULL)>>40)|
 ((val&0x0000FF0000000000ULL)>>24)|((val&0x000000FF00000000ULL)>>8) |
 ((val&0x00000000FF000000ULL)<<8) |((val&0x0000000000FF0000ULL)<<24)|
 ((val&0x000000000000FF00ULL)<<40)|((val&0x00000000000000FFULL)<<56);
 }


/*-----------------------------------------------------------------------*/

 B msgpackNew                          (_msgpack*msgpack)
 {
 B ret;
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 aaMemoryFill(msgpack,sizeof(_msgpack),0);
 msgpack->magic=aaHPP(msgpackNew);
 if((ret=aaMemoryUnitAllocate(&msgpack->mun,msgpack->mun.bytes+_32K))!=YES) { oops; }
 return RET_YES;
 }




 B msgpackDelete                       (_msgpack*msgpack)
 {
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 aaMemoryUnitRelease(&msgpack->mun);
 aaMemoryFill(msgpack,sizeof(_msgpack),0);
 return RET_YES;
 }





 B msgpackReset                        (_msgpack*msgpack)
 {
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 msgpack->mun.used=0;
 return RET_YES;
 }




 B msgpackAppend                       (_msgpack*msgpack,H bytes,VP buf)
 {
 B ret;
 BP bp;
 H i,left;
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 if(bytes==0) { aaStringLen(buf,&bytes); }
 bp=(BP)buf;
 for(i=0;i<bytes;i++)
  {
  left=msgpack->mun.bytes-msgpack->mun.used;
  if(left<100)
   {
   if((ret=aaMemoryUnitReAllocate(&msgpack->mun,msgpack->mun.bytes+((msgpack->mun.bytes/4)+_4K)))!=YES) { oops; }
   aaDebugf("!!!!!! realloc");
   left=msgpack->mun.bytes-msgpack->mun.used;
   }
  msgpack->mun.mem[msgpack->mun.used]=bp[i];
  msgpack->mun.used++;
  }
 return RET_YES;
 }




 B msgpackAppendByte                   (_msgpack*msgpack,B val)
 {
 return(msgpackAppend(msgpack,1,&val));
 }



 B msgpackAppendNil                    (_msgpack*msgpack)
 {
 return(msgpackAppendByte(msgpack,0xc0));
 }



 B msgpackAppendBool                   (_msgpack*msgpack,B val)
 {
 if(val) { return(msgpackAppendByte(msgpack,0xc3)); }
 return(msgpackAppendByte(msgpack,0xc2));
 }



 B msgpackAppendInt                    (_msgpack*msgpack,H size,H val)
 {
 B ret;
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 if((ret=msgpackAppendByte(msgpack,0xce))!=YES) { oops; return ret; }
 val=aaNumSwapDword(val);
 if((ret=msgpackAppend(msgpack,4,&val))!=YES) { oops; return ret; }
 if(size) {}
 return RET_YES;
 }




 B msgpackAppendBin                    (_msgpack*msgpack,H size,H bytes,VP buf)
 {
 B ret;
 BP bp;
 H i,left,len;
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 switch(size)
  {
  case 1:
  if((ret=msgpackAppendByte(msgpack,0xc4))!=YES) { oops; return ret; }
  len=bytes;
  if((ret=msgpackAppend(msgpack,size,&len))!=YES) { oops; return ret; }
  break;

  case 2:
  if((ret=msgpackAppendByte(msgpack,0xc5))!=YES) { oops; return ret; }
  len=aaNumSwapWord(bytes);
  if((ret=msgpackAppend(msgpack,size,&len))!=YES) { oops; return ret; }
  break;

  case 4:
  if((ret=msgpackAppendByte(msgpack,0xc6))!=YES) { oops; return ret; }
  len=aaNumSwapDword(bytes);
  if((ret=msgpackAppend(msgpack,size,&len))!=YES) { oops; return ret; }
  break;

  default:
  oof;
  return RET_FAILED;
  }
 bp=(BP)buf;
 for(i=0;i<bytes;i++)
  {
  left=msgpack->mun.bytes-msgpack->mun.used;
  if(left<100)
   {
   //aaDebugf("!!!!!! zz realloc used=%i bytes=%i left=%i to=%i ",msgpack->mun.used,msgpack->mun.bytes,left,msgpack->mun.bytes+((msgpack->mun.bytes/4)+_1K));
   if((ret=aaMemoryUnitReAllocate(&msgpack->mun,msgpack->mun.bytes+((msgpack->mun.bytes/3)+_8K)))!=YES) { oops; }
   left=msgpack->mun.bytes-msgpack->mun.used;
   }
  msgpack->mun.mem[msgpack->mun.used]=bp[i];
  msgpack->mun.used++;
  }
 return RET_YES;
 }






 B msgpackAppendMap                    (_msgpack*msgpack,H count)
 {
 H mc;
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 mc=0x80;
 mc+=count;
 return(msgpackAppendByte(msgpack,(B)mc));
 }





 B msgpackAppendArray                  (_msgpack*msgpack,H count)
 {
 H mc;
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 mc=0x90;
 mc+=count;
 return(msgpackAppendByte(msgpack,(B)mc));
 }





 B msgpackAppendFixStr                 (_msgpack*msgpack,VP fmt,...)
 {
 B ret;
 H left;
 aaVargsf32K(fmt);
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 left=msgpack->mun.bytes-msgpack->mun.used;
 if(left<(str32k.len+_1K))
  {
  aaDebugf("!!!!!! dddd  realloc used=%i bytes=%i left=%i to=%i ",msgpack->mun.used,msgpack->mun.bytes,left,msgpack->mun.bytes+((msgpack->mun.bytes/4)+_1K));
  if((ret=aaMemoryUnitReAllocate(&msgpack->mun,msgpack->mun.bytes+(str32k.len+_4K)))!=YES) { oops; }
  left=msgpack->mun.bytes-msgpack->mun.used;
  }
 msgpack->mun.mem[msgpack->mun.used]=(0xa0+str32k.len);
 msgpack->mun.used++;
 aaMemoryCopy(&msgpack->mun.mem[msgpack->mun.used],str32k.len,str32k.buf);
 msgpack->mun.used+=str32k.len;
 return RET_YES;
 }






 B msgpackAppendStr8                   (_msgpack*msgpack,VP fmt,...)
 {
 B ret;
 H left;
 aaVargsf32K(fmt);
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 left=msgpack->mun.bytes-msgpack->mun.used;
 if(left<(str32k.len+_1K))
  {
  aaDebugf("!!!!!! fff realloc");
  if((ret=aaMemoryUnitReAllocate(&msgpack->mun,msgpack->mun.bytes+(str32k.len+_4K)))!=YES) { oops; }
  left=msgpack->mun.bytes-msgpack->mun.used;
  }
 msgpack->mun.mem[msgpack->mun.used]=(0xd9);
 msgpack->mun.used++;
 msgpack->mun.mem[msgpack->mun.used]=(B)str32k.len;
 msgpack->mun.used++;
 aaMemoryCopy(&msgpack->mun.mem[msgpack->mun.used],str32k.len,str32k.buf);
 msgpack->mun.used+=str32k.len;
 return RET_YES;
 }




 B msgpackAppendStr16                  (_msgpack*msgpack,VP fmt,...)
 {
 B ret;
 H left,len;
 aaVargsf32K(fmt);
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 left=msgpack->mun.bytes-msgpack->mun.used;
 if(left<(str32k.len+_1K))
  {
  aaDebugf("!!!!!! ggg realloc");
  if((ret=aaMemoryUnitReAllocate(&msgpack->mun,msgpack->mun.bytes+(str32k.len+_4K)))!=YES) { oops; }
  left=msgpack->mun.bytes-msgpack->mun.used;
  }
 msgpack->mun.mem[msgpack->mun.used]=(0xda);
 msgpack->mun.used++;
 len=aaNumSwapWord(str32k.len);
 if((ret=msgpackAppend(msgpack,2,&len))!=YES) { oops; return ret; }
 aaMemoryCopy(&msgpack->mun.mem[msgpack->mun.used],str32k.len,str32k.buf);
 msgpack->mun.used+=str32k.len;
 return RET_YES;
 }





 B msgpackAppendDouble                 (_msgpack*msgpack,D val)
 {
 B ret;
 Q temp_val;
 D result;
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 memcpy(&temp_val,&val,sizeof(D));
 temp_val=((temp_val&0x00000000000000FFULL)<<56)|
          ((temp_val&0x000000000000FF00ULL)<<40)|
          ((temp_val&0x0000000000FF0000ULL)<<24)|
          ((temp_val&0x00000000FF000000ULL)<<8) |
          ((temp_val&0x000000FF00000000ULL)>>8) |
          ((temp_val&0x0000FF0000000000ULL)>>24)|
          ((temp_val&0x00FF000000000000ULL)>>40)|
          ((temp_val&0xFF00000000000000ULL)>>56);
 memcpy(&result,&temp_val,sizeof(D));
 if((ret=msgpackAppendByte(msgpack,0xcb))!=YES) { oops; return ret; }
 if((ret=msgpackAppend(msgpack,8,&result))!=YES) { oops; return ret; }
 return RET_YES;
 }




 B msgpackAppendFloat                  (_msgpack*msgpack,F val)
 {
 B ret;
 H temp_val;
 F result;
 if(msgpack==NULL) { return RET_MISSINGPARM; }
 if(msgpack->magic!=aaHPP(msgpackNew)) { return RET_NOTINITIALIZED; }
 memcpy(&temp_val,&val,sizeof(F));
 temp_val=((temp_val&0x000000FF)<<24)|((temp_val&0x0000FF00)<<8)|
          ((temp_val&0x00FF0000)>>8)|((temp_val&0xFF000000)>>24);
 memcpy(&result,&temp_val,sizeof(F));
 if((ret=msgpackAppendByte(msgpack,0xca))!=YES) { oops; return ret; }
 if((ret=msgpackAppend(msgpack,4,&result))!=YES) { oops; return ret; }
 return RET_YES;
 }


/*-----------------------------------------------------------------------*/

 B fishwokNew                          (_fishwok*fishwok,VP key)
 {
 B ret;
 if(fishwok==NULL) { return RET_MISSINGPARM; }
 aaMemoryFill(fishwok,sizeof(_fishwok),0);
 fishwok->magic=aaHPP(fishwokNew);
 aaStringCopy(fishwok->key,key);
 msgpackNew(&fishwok->msgpack);
 if((ret=aaMemoryAllocate((VP)&fishwok->payload,_8MEG))!=YES) { oops; }
 if((ret=aaMemoryAllocate((VP)&fishwok->sam,_8MEG*2))!=YES) { oops; }
 aaQueCreate(&fishwok->que.handle);
 aaQueStatus(fishwok->que.handle,&fishwok->que.status);
 aaDebugf("%s(key=%s)",__func__,key);
 return RET_YES;
 }




 B fishwokDelete                       (_fishwok*fishwok)
 {
 if(fishwok==NULL) { return RET_MISSINGPARM; }
 if(fishwok->magic!=aaHPP(fishwokNew)) { return RET_NOTINITIALIZED; }
 msgpackDelete(&fishwok->msgpack);
 aaMemoryRelease(fishwok->payload);
 aaMemoryRelease(fishwok->sam);
 aaNetWebsocketClientDelete(&fishwok->wsc);
 aaQueDestroy(fishwok->que.handle);
 aaMemoryFill(fishwok,sizeof(_fishwok),0);
 return RET_YES;
 }




 B fishwokReference                    (_fishwok*fishwok,H vid,H len,VP mem,VP fmt,...)
 {
 B ret;
 H lmx;
 aaVargsf32K(fmt);
 if(fishwok==NULL) { return RET_MISSINGPARM; }
 if(fishwok->magic!=aaHPP(fishwokNew)) { return RET_NOTINITIALIZED; }
 if(fishwok->stage<25) { oof; return RET_BADSTATE; }

 msgpackReset(&fishwok->msgpack);
 msgpackAppendMap(&fishwok->msgpack,2);
 msgpackAppendFixStr(&fishwok->msgpack,"event");
 msgpackAppendFixStr(&fishwok->msgpack,"start");
 msgpackAppendFixStr(&fishwok->msgpack,"request");
 msgpackAppendMap(&fishwok->msgpack,6);
  //1
  msgpackAppendFixStr(&fishwok->msgpack,"text");
  msgpackAppendFixStr(&fishwok->msgpack,"");
 //2
  msgpackAppendFixStr(&fishwok->msgpack,"latency");
  //msgpackAppendFixStr(&fishwok->msgpack,"low");
 // msgpackAppendFixStr(&fishwok->msgpack,"normal");
 msgpackAppendFixStr(&fishwok->msgpack,"balanced");
  //3
  msgpackAppendFixStr(&fishwok->msgpack,"format");
  msgpackAppendFixStr(&fishwok->msgpack,"pcm");
 //4
 msgpackAppendFixStr(&fishwok->msgpack,"normalize");
 msgpackAppendBool(&fishwok->msgpack,0);

  ///msgpackAppendFixStr(&fishwok->msgpack,"sample_rate");
  ///msgpackAppendInt(&fishwok->msgpack,4,48000);
  //msgpackAppendDouble(&fishwok->msgpack,48000.0);

 //5
  //msgpackAppendFixStr(&fishwok->msgpack,"temperature");
  //msgpackAppendDouble(&fishwok->msgpack,0.7);

 //6
 //msgpackAppendFixStr(&fishwok->msgpack,"top_p");
 //msgpackAppendDouble(&fishwok->msgpack,0.7);

 //6
 //msgpackAppendFixStr(&fishwok->msgpack,"repetition_penalty");
 //msgpackAppendDouble(&fishwok->msgpack,1.2);

 //7
  msgpackAppendFixStr(&fishwok->msgpack,"prosody");
  msgpackAppendMap(&fishwok->msgpack,2);
  msgpackAppendFixStr(&fishwok->msgpack,"speed");
  msgpackAppendDouble(&fishwok->msgpack,0.9);
  msgpackAppendFixStr(&fishwok->msgpack,"volume");
  msgpackAppendDouble(&fishwok->msgpack,0.0);

  if(vid==0)  {   if(len==0||str32k.buf[0]==0) { oof; }   }
  else        {   if(len!=0||str32k.buf[0]!=0) { oof; }   }


 switch(vid)
  {
  default: oof; break;

  case 0:
  lmx=_512K;
  if(len>lmx) { aaDebugf("quantizing clone waveform from %i to %i (q=%.2f%%)",len,lmx,aaNumPercentIs(lmx,len)); len=lmx; }
  msgpackAppendFixStr(&fishwok->msgpack,"references");
  msgpackAppendArray(&fishwok->msgpack,1);
  msgpackAppendMap(&fishwok->msgpack,2);
  msgpackAppendFixStr(&fishwok->msgpack,"audio");
  msgpackAppendBin(&fishwok->msgpack,4,len,mem);
  msgpackAppendFixStr(&fishwok->msgpack,"text");
  msgpackAppendStr8(&fishwok->msgpack,"%s",str32k.buf);//I just found another 7 databases services new south wales is one for the public trustee");
  break;

  case 1: //scary voice
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"d13f84b987ad4f22b56d2b47f4eb838e");
  break;

  case 2: //somebody
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"fdd99dfa9a6440e0b56665e9effa85ec");
  break;

  case 3: //anthony albanese
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"6a948a5e34f8413aaf87386d9451a19e");
  aaDebugf("albanese");
  break;

  case 4: //some girl
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"0d9f08bedd144aba96fd487aa614cc53");
  break;


  case 5: //Mortal Kombat,Pedro
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"d13f84b987ad4f22b56d2b47f4eb838e");
  break;

  case 6: //Super Smash Bros. 4/Ultimate Announce
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"90e65eaaf50e4470b8e6d43ee6afd7d5");
  break;

  case 7: //eric south park
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"b4f55643a15944e499defe42964d2ebf");
  break;

  case 8: //kyle soutg park
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"9830641fbcd5492392caf02aad4b348d");
  break;

  case 9: //shelly south park
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"61a8cdc3391f42829ca5cc066b0db9cd");
  break;

  case 10: //bill burr
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"9f269543d66d4e53aa74de8fdc23413d");
  aaDebugf("bill burr");
  break;


  case 11: //angry indian
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"8e468a7c906648e3bb4cb7c08185b14a");
  break;

  case 12: //drill sargeant
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"94a70b701598459592ac2f9f5fbbd661");
  break;

  case 13: //australian barb
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"6461af367e71445a8ad8e69b78cacd35");
  aaDebugf("chardi ");
  break;

  case 14: //netyahu
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"bb2efc2ca71c41bc96cbbb1f10f97015");
  break;

  case 15: //armenian
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"c76040e3b63d400c999d153c3b9141f3");
  break;

  case 16: //cockney
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"2da039d5b3dd4a0bb9ebfd49180facae");
  break;

  case 17: //child
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"4e407b98cb034f74b3863ec33c567c83");
  break;

  case 18: //chinese man
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"6d67b892daa74c3088524b8a92c5dff6");
  break;

  case 19: //ashod
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"d36061db5db44106a977a6ab9974fa10");
  break;

  case 20: //amy
  msgpackAppendFixStr(&fishwok->msgpack,"reference_id");
  msgpackAppendStr8(&fishwok->msgpack,"9c30e1b9b3d546e6a452c722866741e8");
  break;
  }

 /// aaDebugf("about to pkt write main, len=%i  used=%i bytes=%i",len,fishwok->msgpack.mun.used,fishwok->msgpack.mun.bytes);
 ///aaDebugf("about to pkt write main,  used=%i bytes=%i",fishwok->msgpack.mun.used,fishwok->msgpack.mun.bytes);
 if((ret=aaNetWebsocketClientPktWrite(&fishwok->wsc,2,1,fishwok->msgpack.mun.used,fishwok->msgpack.mun.mem))!=YES) { oops; }
 fishwok->stage=30;
 return RET_YES;
 }






 B fishwokWritef                       (_fishwok*fishwok,VP fmt,...)
 {
 B ret;
 B str[_32K];
 aaVargsf32K(fmt);
 if(fishwok==NULL) { return RET_MISSINGPARM; }
 if(fishwok->magic!=aaHPP(fishwokNew)) { return RET_NOTINITIALIZED; }
 if(fishwok->stage!=30) { oof; return RET_BADSTATE; }
 fishwok->is_ready=NO;
 msgpackReset(&fishwok->msgpack);
 msgpackAppendMap(&fishwok->msgpack,2);
 msgpackAppendFixStr(&fishwok->msgpack,"event");
 msgpackAppendFixStr(&fishwok->msgpack,"text");
 msgpackAppendFixStr(&fishwok->msgpack,"text");
 aaStringCopyf(str,"%s",str32k.buf);
 aaStringUnQuote(str,0,0);
 msgpackAppendStr16(&fishwok->msgpack,"%s ",str);
 if((ret=aaNetWebsocketClientPktWrite(&fishwok->wsc,2,1,fishwok->msgpack.mun.used,fishwok->msgpack.mun.mem))!=YES) { oops; }
 fishwok->stage=30;
 fishwokFlush(fishwok);
 return RET_YES;
 }





 B fishwokFlush                        (_fishwok*fishwok)
 {
 B ret;
 if(fishwok==NULL) { return RET_MISSINGPARM; }
 if(fishwok->magic!=aaHPP(fishwokNew)) { return RET_NOTINITIALIZED; }
 if(fishwok->stage!=30) { oof; return RET_BADSTATE; }
 msgpackReset(&fishwok->msgpack);
 msgpackAppendMap(&fishwok->msgpack,1);
 msgpackAppendFixStr(&fishwok->msgpack,"event");
 msgpackAppendFixStr(&fishwok->msgpack,"flush");
 if((ret=aaNetWebsocketClientPktWrite(&fishwok->wsc,2,1,fishwok->msgpack.mun.used,fishwok->msgpack.mun.mem))!=YES) { oops; }
 return RET_YES;
 }






 B fishwokYield                        (_fishwok*fishwok)
 {
 B ret;
 H go,to;
 B tok[_2K];
 B text[_8K];
 H ib,pos,left,npos,as,vv;
 BP bp;
 Q temp_val;
 //H vv,cc;
 D result;
 H osamples;
 _fishcode*fico;
 //_fishcode fc;
 H fslen;

 if(fishwok==NULL) { return RET_MISSINGPARM; }
 if(fishwok->magic!=aaHPP(fishwokNew)) { return RET_NOTINITIALIZED; }
 go=0;
 to=13; //!! zartx
 while(1)
  {
  if((go++)>=to)   {   break;   }

  switch(fishwok->stage)
   {
   case 0:
   fishwok->stage=10;
   break;


   case 10:
   aaStringCopyf(tok,"Bearer %s",fishwok->key);
   if((ret=aaNetWebsocketClientNew(&fishwok->wsc,0,0,"api.fish.audio",0,443,1,tok,"/v1/tts/live"))!=YES) { oops; }
   fishwok->stage=20;
   break;



   case 20:
   if((ret=aaNetWebsocketClientYield(&fishwok->wsc))!=YES) { oops; }
   if(fishwok->wsc.cd->is_ready!=YES) { break; }
   aaDebugf("connected to fisjh");
   fishwok->stage=25;
   fishwok->stage=30;
   break;



   case 25:
   if((ret=aaNetWebsocketClientYield(&fishwok->wsc))!=YES) { oops; }
   break;


   case 30:
   if((ret=aaNetWebsocketClientYield(&fishwok->wsc))!=YES) { oops; }
   if(aaNetWebsocketClientPktRead(&fishwok->wsc,&fishwok->wsh,fishwok->payload)!=YES) { break;  }
   ib=fishwok->wsh.bytes;
   fishwok->payload[ib+0]=0;
   if((ib%2)!=0)    {    aaDebugf("ib=%i",ib);   break;    }
   fishwok->man_phaze=10;
   fishwok->man_pos=0;
   fishwok->man_ib=ib;
   left=fishwok->man_ib-fishwok->man_pos;
   fishwok->code_count=0;
   bp=(BP)&fishwok->payload[0];
   while(1)
    {
    if(fishwok->man_phaze==0)   { break; }
    left=fishwok->man_ib-fishwok->man_pos;
    if(left==0)
     {
     fishwok->is_ready=YES;
     #if 0
     for(cc=0;cc<fishwok->code_count;cc++)
      {
      fico=(_fishcode*)&fishwok->code[0];
      fico+=cc;
      if(cc==0) aaDebugf(" ");
      aaDebugf("cc=%i cmd=%02x pos=%-6i size=%-6i plus=%-6i more=%-6i tl=%-6i text=[%s]",cc,fico->cmd,fico->pos,fico->size,fico->plus,fico->more,fico->tl,fico->text);
      }
     #endif
     break;
     }
    //---------------
    pos=fishwok->man_pos;
    fico=(_fishcode*)&fishwok->code[0];
    fico+=fishwok->code_count;
    switch(fishwok->man_phaze)
     {
     default:
     //aaDebugf("ph=%i",fishwok->man_phaze);
     break;

     case 10:
     fico->diz[0]=0;
     fico->cat=0;
     fico->cmd=bp[pos];
     fico->pos=pos;
     fico->size=0;
     fico->plus=0;
     fico->more=0;
     fico->tl=0;
     fico->text[fico->tl]=0;
     fico->ms=aaMsRunning();
     while(1)
      {
      if(fico->cmd<=0x7f)
       {
       aaStringCopyf(fico->diz,"posFixInt");
       fico->cat=MPCAT_FIXINT;
       fico->size=1;
       fico->plus=0;
       fico->more=0;//fico->cmd-0x80;
       aaStringCopyf(fico->text,"_fixInt %i_",fico->cmd-0x80);
       npos=pos+(fico->size+fico->plus+fico->more);
       fishwok->code_count++;
       fishwok->man_pos=npos;
       break;
       }

      if(fico->cmd>=0x80&&fico->cmd<=0x8f)
       {
       aaStringCopyf(fico->diz,"fixmap");
       fico->cat=MPCAT_FIXMAP;
       fico->size=1;
       fico->plus=0;
       fico->more=0;//fico->cmd-0x80;
       fico->more=fico->cmd-0x80;
       aaStringCopyf(fico->text,"_fixmap %i_",fico->more);
       npos=pos+(fico->size+fico->plus);//+fico->more);
       fishwok->code_count++;
       fishwok->man_pos=npos;
       break;
       }

      if(fico->cmd>=0x90&&fico->cmd<=0x9f)
       {
       aaStringCopyf(fico->diz,"fixArray");
       fico->cat=MPCAT_FIXARRAY;
       fico->size=1;
       fico->plus=0;
       fico->more=fico->cmd-0x90;
       aa_user_line_executed=__LINE__;
       aaStringCopyf(fico->text,"_fixarray %i_",fico->more);
       npos=pos+(fico->size+fico->plus+fico->more);
       fishwok->code_count++;
       fishwok->man_pos=npos;
       break;
       }

      if(fico->cmd>=0xa0&&fico->cmd<=0xbf)
       {
       aaStringCopyf(fico->diz,"fixstr");
       fico->cat=MPCAT_FIXSTR;
       fico->size=1;
       fico->plus=0;
       fico->more=fico->cmd-0xa0;
       aa_user_line_executed=__LINE__;
       aaStringNCopy(fico->text,&bp[pos+1],fico->more,YES);
       npos=pos+(fico->size+fico->plus+fico->more);
       fishwok->code_count++;
       fishwok->man_pos=npos;
       break;
       }

      if(fico->cmd==0xc0)
       {
       aaStringCopyf(fico->diz,"nill");
       fico->cat=MPCAT_NIL;
       fico->size=1;
       fico->plus=0;
       fico->more=0;
       aa_user_line_executed=__LINE__;
       aaStringCopyf(fico->text,"_nill_");
       npos=pos+(fico->size+fico->plus+fico->more);
       fishwok->code_count++;
       fishwok->man_pos=npos;
       break;
       }

      if(fico->cmd==0xc2||fico->cmd==0xc3)
       {
       aaStringCopyf(fico->diz,"bool");
       fico->cat=MPCAT_BOOL;
       fico->size=1;
       fico->plus=0;
       fico->more=0;
       aa_user_line_executed=__LINE__;
       npos=pos+(fico->size+fico->plus+fico->more);
       fishwok->code_count++;
       fishwok->man_pos=npos;
       break;
       }

      if(fico->cmd>=0xc4&&fico->cmd<=0xc6)
       {
       aaStringCopyf(fico->diz,"bin");
       fico->cat=MPCAT_BIN;
       switch(fico->cmd)
        {
        case 0xc4:
        fico->size=1;
        fico->plus=1;
        fico->more=bp[pos+1];
        aaStringCopyf(fico->text,"_bin8=%i",fico->more);
        as=pos+3;
        npos=pos+(fico->size+fico->plus+fico->more);
        break;

        case 0xc5:
        fico->size=1;
        fico->plus=2;
        aaMemoryCopy(&vv,fico->plus,&bp[pos+1]);
        vv=aaNumSwapWord(vv);
        fico->more=vv;
        aaStringCopyf(fico->text,"_bin16=%i",fico->more);
        as=pos+3;
        npos=pos+(fico->size+fico->plus+fico->more);
        break;

        case 0xc6:
        fico->size=1;
        fico->plus=4;
        aaMemoryCopy(&vv,fico->plus,&bp[pos+1]);
        vv=aaNumSwapDword(vv);
        fico->more=vv;
        aaStringCopyf(fico->text,"_bin32=%i",fico->more);
        as=pos+3;
        npos=pos+(fico->size+fico->plus+fico->more);
        break;
        }

       ///aaDebugf("@@@@@@@@@@ more=%i",fico->more);
       fslen=fico->more;
       #if 1
       if((ret=aaAudioConverterQuick(&am44100_16_1,fslen/2,&bp[as],1.0,&am16000_16_1,&osamples,fishwok->sam))!=YES) { oops; }
       if((ret=aaQueWrite(fishwok->que.handle,osamples*2,fishwok->sam))!=YES) { oops; }
//       aaDebugf(" fslen=%i osa=%i",fslen,osamples);
       #else
       if((ret=aaAudioConverterQuick(&am48000_16_1,fslen/2,&bp[as],1.0,&am16000_16_1,&osamples,fishwok->sam))!=YES) { oops; }
       //osamples=fslen/2;
       aaMemoryCopy(fishwok->sam,osamples*2,&bp[as]);
       //fishwok->sam=&bp[as];
       if((ret=aaQueWrite(fishwok->que.handle,osamples*2,fishwok->sam))!=YES) { oops; }
       #endif


       aaQueStatus(fishwok->que.handle,&fishwok->que.status);
       pos+=fslen;
       fishwok->code_count++;
       fishwok->man_pos=npos;
       break;
       }

      if(fico->cmd==0xca)
       {
       aaStringCopyf(fico->diz,"float");
       fico->cat=MPCAT_FLOAT;
       fico->size=1;
       fico->plus=4;
       memcpy(&temp_val,&bp[pos],sizeof(F));
       temp_val=((temp_val&0x000000FF)<<24)|((temp_val&0x0000FF00)<<8)|
                 ((temp_val&0x00FF0000)>>8)|((temp_val&0xFF000000)>>24);
       memcpy(&result,&temp_val,sizeof(F));
       fico->more=0;
       aaStringCopyf(fico->text,"_float32=%8.3f",result);
       npos=pos+(fico->size+fico->plus+fico->more);
       fishwok->code_count++;
       fishwok->man_pos=npos;
       break;
       }

      if(fico->cmd==0xcb)
       {
       aaStringCopyf(fico->diz,"floaT");
       fico->cat=MPCAT_FLOAT;
       fico->size=1;
       fico->plus=8;
       memcpy(&temp_val,&bp[pos],sizeof(D));
       memcpy(&result,&temp_val,sizeof(D));
       memcpy(&temp_val,&bp[pos],sizeof(D));
       temp_val=swap64(temp_val);
       memcpy(&result,&temp_val,sizeof(D));
       fico->more=0;
       aaStringCopyf(fico->text,"_float64=%8.3f",result);
       npos=pos+(fico->size+fico->plus+fico->more);
       fishwok->code_count++;
       fishwok->man_pos=npos;
       break;
       }


      // str8
      if(fico->cmd==0xd9)
       {
       aaStringCopyf(fico->diz,"str8");
       fico->cat=MPCAT_STR;
       fico->size=1;
       fico->plus=1;
       //memcpy(&temp_val,&bp[pos],sizeof(D));
       //memcpy(&result,&temp_val,sizeof(D));
       fico->more=bp[pos+1];
       aaStringNCopy(text,&bp[pos+1],fico->more,YES);
       aaDebugf("<%s>",text);
       aaStringCopyf(fico->text,"_str8=%i",fico->more);
       npos=pos+(fico->size+fico->plus+fico->more);
       fishwok->code_count++;
       fishwok->man_pos=npos;
       break;
       }

      aaNote(0,"0x%02x",fico->cmd);
      }
     aa_user_line_executed=__LINE__;
     }
    }
   break;
   }
  }
 return RET_YES;
 }





/*-----------------------------------------------------------------------*/

 B deepNew                             (_deep*deep,VP key)
 {
 B ret;
 if(deep==NULL) { return RET_MISSINGPARM; }
 aaMemoryFill(deep,sizeof(_deep),0);
 deep->magic=aaHPP(deepNew);
 aaStringCopy(deep->key,key);
 if((ret=aaMemoryAllocate((VP)&deep->zz_data,_8MEG))!=YES) { oops; }
 aaQueCreate(&deep->que.handle);
 aaQueStatus(deep->que.handle,&deep->que.status);
 return RET_YES;
 }



 B deepDelete                          (_deep*deep)
 {
 if(deep==NULL) { return RET_MISSINGPARM; }
 if(deep->magic!=aaHPP(deepNew)) { return RET_NOTINITIALIZED; }
 aaMemoryRelease(deep->zz_data);
 aaQueDestroy(deep->que.handle);
 aaNetWebsocketClientDelete(&deep->wsc);
 aaMemoryFill(deep,sizeof(_deep),0);
 return RET_YES;
 }





 B deepWrite                           (_deep*deep,H len,VP mem)
 {
 B ret;
 if(deep==NULL) { return RET_MISSINGPARM; }
 if(deep->magic!=aaHPP(deepNew)) { return RET_NOTINITIALIZED; }
 if(deep->stage!=30&&deep->stage!=3000) { aaDebugf("@@@@@@@@@@@@@@@@@@@@@@@@@@"); }
// if(deep->stage!=30) { return RET_BADSTATE; }
 if((ret=aaNetWebsocketClientPktWrite(&deep->wsc,2,1,len,mem))!=YES) { oops; }
 return RET_YES;
 }





 B deepFlush                           (_deep*deep)
 {
 B ret;
 if(deep==NULL) { return RET_MISSINGPARM; }
 if(deep->magic!=aaHPP(deepNew)) { return RET_NOTINITIALIZED; }
 if(deep->stage!=30) { return RET_BADSTATE; }
 if((ret=aaNetWebsocketClientPktWritef(&deep->wsc,1,1,"{\"type\": \"Finalize\"}"))!=YES) { oops; }
 return RET_YES;
 }





 B deepDump                            (_deep*deep)
 {
 H c,w;
 if(deep->voice.chan_alt_count==0) { return RET_YES; }
 aaDebugf("-------------------------------------");
 if(1)
  {
  aaDebugf("type=%s",deep->voice.type);
  aaDebugf("duration=%.7f",deep->voice.duration);
  aaDebugf("start=%.7f",deep->voice.start);
  aaDebugf("is_final=%c",deep->voice.is_final);
  aaDebugf("speech_final=%c",deep->voice.speech_final);
  aaDebugf("from_finalize=%c",deep->voice.from_finalize);
  #if 0
  aaDebugf("meta_request_id=%s",deep->voice.meta_request_id);
  aaDebugf("meta_model_info_name=%s",deep->voice.meta_model_info_name);
  aaDebugf("meta_model_info_version=%s",deep->voice.meta_model_info_version);
  aaDebugf("meta_model_info_arch=%s",deep->voice.meta_model_info_arch);
  aaDebugf("meta_model_uuid=%s",deep->voice.meta_model_uuid);
  #endif
  aaDebugf("chan_alt_transcript=%s",deep->voice.chan_alt_transcript);
  ///aaDebugf("chan_alt_confidence=%.6f",deep->voice.chan_alt_confidence);
  aaDebugf("chan_alt_count=%i",deep->voice.chan_alt_count);
  }
 else
  {
  aaDebugf("chan_alt_transcript=%s",deep->voice.chan_alt_transcript);
  }
 for(c=0;c<DEEP_MAX_CHANNELS;c++)
  {
  if(c>=deep->voice.chan_alt_count) { break; }
  aaDebugf("chan_alt_word_count[%i]=%i",c,deep->voice.chan_alt_word_count[c]);
  for(w=0;w<DEEP_MAX_WORDS;w++)
   {
   if(w>=deep->voice.chan_alt_word_count[c]) { break; }
   aaDebugf("chan_alt_words[%i][%i].word=%s",c,w,deep->voice.chan_alt_words[c][w].word);
   #if 0
   aaDebugf("chan_alt_words[%i][%i].start=%-7.3f",c,w,deep->voice.chan_alt_words[c][w].start);
   aaDebugf("chan_alt_words[%i][%i].end=%-7.3f",c,w,deep->voice.chan_alt_words[c][w].end);
   aaDebugf("chan_alt_words[%i][%i].confidence=%-7.3f",c,w,deep->voice.chan_alt_words[c][w].confidence);
   aaDebugf("chan_alt_words[%i][%i].pword=%s",c,w,deep->voice.chan_alt_words[c][w].pword);
   #endif
   }
  }
 return RET_YES;
 }




 B deepGather                          (_deep*deep,_textreader*textreader)
 {
 B ret;
 H li,chars,pos,w,a;
 B cmp[_32K];
 B key[_64K];
 B txt[_256K];
 N which,what;
// B ok;
 D dub;
 _deepvoice vox;


 if(textreader==NULL) { return RET_BADPARM; }
 if(textreader->magic!=(H)(PP)aaTextReaderNew) { return RET_NOTINITIALIZED; }
 if(textreader->is_initialized!=YES) {  return RET_NOTINITIALIZED; }
 aaMemoryFill(&vox,sizeof(_deepvoice),0);
 for(li=0;li<textreader->line_count;li++)
  {
  if((ret=aaTextReaderLineGet(textreader,li,&chars,txt))!=YES) { oops; break; }
  if((ret=aaStringFindChar(txt,chars,&pos,':',YES,0,YES))!=YES) { oops; break; }
  if(pos==F32) { oof; break; }
  aaStringNCopy(key,txt,pos,YES);
  a=0;
  while(1)
   {
   if(key[0]=='i'||key[0]=='s'||key[0]=='f'||key[0]=='d'||key[0]=='t')
    {
    aaStringIsIString(key,&which,"is_final","speech_final","from_finalize",
                                 "start","duration","type",0);
    if(which>=0&&which<=2)
     {
     aaStringIsIString(&txt[pos+1],&what,"true","false",0);
     if(which==0&&what==0) { vox.is_final='t'; break; }
     if(which==0&&what==1) { vox.is_final='f'; break; }
     if(which==1&&what==0) { vox.speech_final='t'; break; }
     if(which==1&&what==1) { vox.speech_final='f'; break; }
     if(which==2&&what==0) { vox.from_finalize='t'; break; }
     if(which==2&&what==1) { vox.from_finalize='f'; break; }
     }
    if(which>=3&&which<=4)
     {
     if(aaStringToDouble(&txt[pos+1],0,&dub)==YES)
      {
      if(which==3) { vox.start=dub; break; }
      if(which==4) { vox.duration=dub; break; }
      }
     }
    if(which==5)
     {
     aaStringCopy(vox.type,&txt[pos+1]);
     break;
     }
    }
    //-----------
   if(key[0]=='c')
    {
    aaStringCopyf(cmp,"channel.alternatives[%i].transcript",a);
    if(aaStringNICompare(key,cmp,F32,0)==YES)
     {
     aaStringCopy(vox.chan_alt_transcript,&txt[pos+1]);
     aaStringUnQuote(vox.chan_alt_transcript,0,0);
     break;
     }
    aaStringCopyf(cmp,"channel.alternatives[%i].confidence",a);
    if(aaStringNICompare(key,cmp,F32,0)==YES)
     {
     if(aaStringToDouble(&txt[pos+1],0,&dub)==YES)
      {
      vox.chan_alt_confidence=dub;
      break;
      }
     }
    }
   //-----------
   for(w=0;w<DEEP_MAX_WORDS;w++)
    {
    if(key[0]=='c')
     {
     aaStringCopyf(cmp,"channel.alternatives[%i].words[%i].word",a,w);
     if(aaStringNICompare(key,cmp,F32,0)==YES)
      {
      if(vox.chan_alt_word_map[w]==0) { vox.chan_alt_word_map[w]=1; vox.chan_alt_word_count[a]++; }
      aaStringCopy(vox.chan_alt_words[a][w].word,&txt[pos+1]);
      aaStringUnQuote(vox.chan_alt_words[a][w].word,0,0);
      break;
      }
     aaStringCopyf(cmp,"channel.alternatives[%i].words[%i].start",a,w);
     if(aaStringNICompare(key,cmp,F32,0)==YES)
      {
      if(aaStringToDouble(&txt[pos+1],0,&dub)==YES)
       {
       if(vox.chan_alt_word_map[w]==0) { vox.chan_alt_word_map[w]=1; vox.chan_alt_word_count[a]++; }
       vox.chan_alt_words[a][w].start=dub;
       break;
       }
      }
     aaStringCopyf(cmp,"channel.alternatives[%i].words[%i].end",a,w);
     if(aaStringNICompare(key,cmp,F32,0)==YES)
      {
      if(aaStringToDouble(&txt[pos+1],0,&dub)==YES)
       {
       if(vox.chan_alt_word_map[w]==0) { vox.chan_alt_word_map[w]=1; vox.chan_alt_word_count[a]++; }
       vox.chan_alt_words[a][w].end=dub;
       break;
       }
      }
     aaStringCopyf(cmp,"channel.alternatives[%i].words[%i].confidence",a,w);
     if(aaStringNICompare(key,cmp,F32,0)==YES)
      {
      if(aaStringToDouble(&txt[pos+1],0,&dub)==YES)
       {
       if(vox.chan_alt_word_map[w]==0) { vox.chan_alt_word_map[w]=1; vox.chan_alt_word_count[a]++; }
       vox.chan_alt_words[a][w].confidence=dub;
       break;
       }
      }
     aaStringCopyf(cmp,"channel.alternatives[%i].words[%i].punctuated_word",a,w);
     if(aaStringNICompare(key,cmp,F32,0)==YES)
      {
      if(vox.chan_alt_word_map[w]==0) { vox.chan_alt_word_map[w]=1; vox.chan_alt_word_count[a]++; }
      aaStringCopy(vox.chan_alt_words[a][w].pword,&txt[pos+1]);
      aaStringUnQuote(vox.chan_alt_words[a][w].pword,0,0);
      break;
      }
     }
    }
   //-----------
   if(key[0]=='m')
    {
    if(aaStringNICompare(key,"metadata.request_id",F32,0)==YES)
     {
     aaStringCopy(vox.meta_request_id,&txt[pos+1]);
     aaStringUnQuote(vox.meta_request_id,0,0);
     break;
     }
    if(aaStringNICompare(key,"metadata.model_info.name",F32,0)==YES)
     {
     aaStringCopy(vox.meta_model_info_name,&txt[pos+1]);
     aaStringUnQuote(vox.meta_model_info_name,0,0);
     break;
     }
    if(aaStringNICompare(key,"metadata.model_info.version",F32,0)==YES)
     {
     aaStringCopy(vox.meta_model_info_version,&txt[pos+1]);
     aaStringUnQuote(vox.meta_model_info_version,0,0);
     break;
     }
    if(aaStringNICompare(key,"metadata.model_info.arch",F32,0)==YES)
     {
     aaStringCopy(vox.meta_model_info_arch,&txt[pos+1]);
     aaStringUnQuote(vox.meta_model_info_arch,0,0);
     break;
     }
    if(aaStringNICompare(key,"metadata.model_uuid",F32,0)==YES)
     {
     aaStringCopy(vox.meta_model_uuid,&txt[pos+1]);
     aaStringUnQuote(vox.meta_model_uuid,0,0);
     break;
     }
    }
   a++;
   if(a>=DEEP_MAX_CHANNELS) {  break; }
   }
  //aaMemoryCopy(&deep->voice,sizeof(_deepvoice),&vox);
  }
 aaMemoryCopy(&deep->voice,sizeof(_deepvoice),&vox);
 deep->voice.chan_alt_count=0;
 for(a=0;a<DEEP_MAX_CHANNELS;a++)
  {
  if(deep->voice.chan_alt_word_count[a]==0) { break; }
  deep->voice.chan_alt_count++;
  }
 return RET_YES;
 }






 B deepYield                           (_deep*deep)
 {
 B ret;
 H ita;
 B tok[_1K];
 _textreader trd;
 B etc[_2K];
 B aft[_32K];
 B bill[_16K];
 H cl,bi;
 //H didi,left;
 //B ok;
 D till;
 Q ms,el;
 H li,left;

 if(deep==NULL) { return RET_MISSINGPARM; }
 if(deep->magic!=aaHPP(deepNew)) { return RET_NOTINITIALIZED; }
 ita=2; //========zartx
 while(ita--)
  {
  switch(deep->stage)
   {
   case 0:
   deep->stage=10;
   break;

   case 10:
   aaStringCopyf(tok,"Token %s",deep->key);
   aaStringNull(etc);
   #if 1
   aaStringAppendf(etc,"&filler_words=true");
   //aaStringAppendf(etc,"&vad_events=false");
   //aaStringAppendf(etc,"&punctuate=true");
   //aaStringAppendf(etc,"&profanity_filter=false");
   //aaStringAppendf(etc,"&numerals=true");
   //aaStringAppendf(etc,"&endpointing=false");
   //aaStringAppendf(etc,"&endpointing=600");
   //aaStringAppendf(etc,"&endpointing=1000");
   //aaStringAppendf(etc,"&endpointing=150");
   aaStringAppendf(etc,"&endpointing=10");
   aaStringAppendf(etc,"&model=nova-3");
   aaStringAppendf(etc,"&interim_results=true");
//  aaStringAppendf(etc,"&interim_results=false");
   #endif

   #if 0
   aaStringAppendf(etc,"&filler_words=true");
   aaStringAppendf(etc,"&vad_events=false");
   aaStringAppendf(etc,"&punctuate=false");
   aaStringAppendf(etc,"&profanity_filter=false");
   aaStringAppendf(etc,"&numerals=true");
   aaStringAppendf(etc,"&endpointing=70");
   aaStringAppendf(etc,"&model=nova-3");
   aaStringAppendf(etc,"&interim_results=true");
   aaStringAppendf(etc,"&utterances=true");
   aaStringAppendf(etc,"&utterance_end_ms=1234");
   aaStringAppendf(etc,"&smart_format=false");
   #endif

   #if 0
   aaStringAppendf(etc,"&filler_words=true");
   aaStringAppendf(etc,"&vad_events=false");
   aaStringAppendf(etc,"&punctuate=false");
   aaStringAppendf(etc,"&profanity_filter=false");
   aaStringAppendf(etc,"&numerals=false");
   aaStringAppendf(etc,"&endpointing=500");
   aaStringAppendf(etc,"&model=nova-3");
   aaStringAppendf(etc,"&interim_results=true");
   aaStringAppendf(etc,"&utterances=false");
   //aaStringAppendf(etc,"&utterance_end_ms=1234");
   aaStringAppendf(etc,"&smart_format=false");
   #endif


   if((ret=aaNetWebsocketClientNew(&deep->wsc,0,0,"api.deepgram.com",0,443,1,tok,"/v1/listen?encoding=linear16&channels=1&sample_rate=16000%s",etc))!=YES) { oops; }
#if 0
   deep->spee_cur_start=-123456.0;
   deep->spee_cur_duration=0;
   deep->spee_cur_word_idx=0;
   deep->spee_cur_word_cnt=0;
   aaDebugf("sizeof(speech)=%i",sizeof(_speechy));
   #endif
   aaDebugf("websockclio nee");
   deep->stage=20;
   break;



   case 20:
   if((ret=aaNetWebsocketClientYield(&deep->wsc))!=YES) { oops; }
   ///aaDebugf("aaa isws=%i ",deep->wsc.cd->is_ready);//delme);
   //if(aaMathRand32(0,100)==0) aaDebugf("zzzz %i %i  ",deep->wsc.call.handle,deep->wsc.cd->delme);
     //aaDebugf("checking %i",deep->wsc.call.handle);
     ///aaDebugf(".%i . %i",deep->wsc.call.status.is_ready,deep->wsc.cd->is_ready);
   if(deep->wsc.cd->is_ready!=YES) { break; }
   if(0) aaDebugf("deep->wsc.cd->is_ready=1");
   if(1) aaDebugf("deep->wsc.call.handle=%i",deep->wsc.call.handle);
   //deep->stage=44;
   //deepbustage=30;
   deep->stage=30;
   deep->stage=3000;
   break;




   case 30:
   if((ret=aaNetWebsocketClientYield(&deep->wsc))!=YES) { oops; }
   if(aaNetWebsocketClientPktRead(&deep->wsc,&deep->wsh,deep->zz_data)!=YES) { break; }
   deep->zz_data[deep->wsh.bytes]=0;
   ms=aaMsRunning();
   if((ret=aaJsonToTextReaderQuick(deep->wsh.bytes,deep->zz_data,&trd))!=YES) { oops; }
   if(1) aaTextReaderDump(&trd,aaTextReaderProc);
   ///aaStringCopyf(cmp,"channel.alternatives[%i].transcript",a);

   if(1) aaDebugf("about to gather %i",deep->wsc.call.handle);
   if((ret=deepGather(deep,&trd))!=YES) { aaDebugf("%s",arets); }
   el=aaMsRunning()-ms;
   if(el) {}
   ///aaDebugf("took %I64d",el);
   if(0) aaTextReaderDump(&trd,aaTextReaderProc);
   if(0) { aaDebugf("%c  %.3f  wix=%i  wc=%i  %s",deep->voice.is_final,deep->voice.start,deep->deep_wix,deep->voice.chan_alt_word_count[0],deep->voice.chan_alt_transcript); }
   if(1) { deepDump(deep);  }
   aaTextReaderDelete(&trd);
   //aaDebugf(" %c  altcnb=%i %.3f  cs=%s",deep->voice.is_final,deep->voice.chan_alt_word_count[0],deep->voice.start,deep->voice.chan_alt_transcript);
    //aaDebugf("%s",deep->voice.chan_alt_transcript);

    //if(deep->voice.is_final!='t') break;
    #if 0
   if(deep->voice.is_final!='t')
    {
    if(deep->voice.chan_alt_word_count[0]>=3)
     {
     //deepDump(deep);
     deepFlush(deep);
     aaDebugf("force flush deep");
     }
    //break;
    }
    #endif

   //aaDebugf(" %c  altcnb=%i %.3f  cs=%s",deep->voice.is_final,deep->voice.chan_alt_word_count[0],deep->voice.start,deep->voice.chan_alt_transcript);
   //if(0) { aaDebugf(" "); deepDump(deep); aaDebugf(" "); }
   //deep->deep_start=deep->voice.start;
   //deep->deep_wix=0;
   if(deep->voice.start!=deep->deep_start)
    {
    //aaStringNull(deep->voice.maker);
    deep->deep_start=deep->voice.start;
    deep->deep_wix=0;
    //aaDebugf("new lione start %.6f wix=0",deep->deep_start);
    //ok=1;
    }


   aaStringNull(bill);
   H cnt=0;
   left=0;
   for(bi=deep->deep_wix;bi<deep->voice.chan_alt_word_count[0];bi++)
    {
    left=deep->voice.chan_alt_word_count[0]-bi;
    if(cnt>=5&&left>=3) break;
    //if(cnt>=3) break;
    //if(cnt>=6&&deep->voice.is_final=='f') break;
    ///if(cnt>=4&&deep->voice.is_final=='f'&&left>=2) break;
    ///if(cnt>=5&&deep->voice.is_final=='f'&&left<4) continue;
    //aaDebugf("xx=dw=%i=%i=%s",deep->deep_wix,bi,deep->voice.chan_alt_words[0][bi].word);
    ///if(deep->deep_wix>bi) { continue; }
    aaStringAppendf(bill,"%s ",deep->voice.chan_alt_words[0][bi].word);
    cnt++;
    }
   till=deep->voice.start+deep->voice.duration;
   aaStringLen(bill,&cl);
   if(cnt>0)
    {
    serverChatWritef("'val':'bill if=%c start=%.3f dur=%.3f til=%.3f  wix=%i newwix=%i cnt=%i left=%i wc=%i cl=%i [%s]'",deep->voice.is_final,deep->voice.start,deep->voice.duration,till,deep->deep_wix,bi,cnt,left,deep->voice.chan_alt_word_count[0],cl,bill);
    //aaDebugf("bill if=%c start=%.3f dur=%.3f til=%.3f  wix=%i newwix=%i cnt=%i left=%i wc=%i cl=%i [%s]",deep->voice.is_final,deep->voice.start,deep->voice.duration,till,deep->deep_wix,bi,cnt,left,deep->voice.chan_alt_word_count[0],cl,bill);
    }
 //  deep->deep_wix=bi;

   //aaDebugf("cl=%i bi=%i %s",cl,bi,bill);
   if(cl>0)
    {
    //aaDebugf("write to deepque cl=%i bi=%i %s",cl,bi,bill);
    aaQueWrite(deep->que.handle,4,&cl);
    aaQueWrite(deep->que.handle,cl,bill);
    aaQueStatus(deep->que.handle,&deep->que.status);
    //aaStringCopy(deep->voice.maker,bill);
    aaDebugf("[%s]",bill);
    //aaDebugf("%c %c %c %-7d t=%-4I64d s=%-6.2f %-4i %-4i %s",   deep->voice.is_final,deep->voice.speech_final,deep->voice.from_finalize,      aaMsRunning(),el,deep->deep_start,deep->deep_wix,deep->voice.chan_alt_word_count[0],bill);
    ///aaDebugf("%c %-7I64d t=%-4I64d s=%-6.2f %-4i %-4i %s",deep->voice.is_final,aaMsRunning(),el,deep->deep_start,deep->deep_wix,deep->voice.chan_alt_word_count[0],bill);
    deep->deep_wix=bi;
    //if(bi>=3)
    if(cnt>=2)
     {
     if(deep->voice.is_final=='t')
      {
      aaDebugf("flushing as cnt=%i of %i",cnt,deep->voice.chan_alt_word_count[0]);
      deepFlush(deep);
      }
     }
    }
   //deep->stage=30;
   break;

   case 3000:
   if((ret=aaNetWebsocketClientYield(&deep->wsc))!=YES) { oops; }
   if(aaNetWebsocketClientPktRead(&deep->wsc,&deep->wsh,deep->zz_data)!=YES) { break; }
   deep->zz_data[deep->wsh.bytes]=0;
///   aaDebugf("%s",deep->zz_data);
   ms=aaMsRunning();
   if((ret=aaJsonToTextReaderQuick(deep->wsh.bytes,deep->zz_data,&trd))!=YES) { oops; }
   if(0) aaTextReaderDump(&trd,aaTextReaderProc);
   while(1)
    {
    if((ret=aaTextReaderLineFind(&trd,0,&li,aft,"type:"))!=YES) { break; }
    aaStringUnQuote(aft,0,0);
    //aaDebugf("%s",aft);
    if(aaStringICompare(aft,"results",0)!=YES) { break; }
    if((ret=aaTextReaderLineFind(&trd,0,&li,aft,"is_final:"))!=YES) { break; }
    //aaDebugf("%s",aft);
    if(aaStringICompare(aft,"true",0)!=YES) { break; }
    if((ret=aaTextReaderLineFind(&trd,0,&li,aft,"channel.alternatives[0].transcript:"))!=YES) { break; }
    aaStringUnQuote(aft,0,0);
    //aaDebugf("%s",aft);
    aaStringLen(aft,&cl);
            aaDebugf("cl=%i [%s]",cl,aft);
    if(cl>0)
     {
     aaQueWrite(deep->que.handle,4,&cl);
     aaQueWrite(deep->que.handle,cl,aft);
     aaQueStatus(deep->que.handle,&deep->que.status);
     }
    break;
    }
   aaTextReaderDelete(&trd);
   break;

   }
  }
 return RET_YES;
 }




/*-----------------------------------------------------------------------*/

 B historyInit                         (_history*history)
 {
 aaMemoryFill(history,sizeof(_history),0);
 history->magic=aaHPP(historyInit);
 history->gid=aaMathRand32(1000,4000);
 return RET_YES;
 }





 B historyPop                          (_history*history,_histo*histo)
 {
 _histo ho;

 histo->role[0]=0;
 histo->content[0]=0;
 if(history->count>0)
  {
  history->count--;
  aaMemoryCopy(&ho,sizeof(_histo),&history->the_histo[history->count]);
  aaMemoryCopy(histo,sizeof(_histo),&ho);
  return RET_YES;
  }
 return RET_FAILED;
 }





 B historyPush                         (_history*history,VP role,VP fmt,...)
 {
 ///B ret;
 _histo ho;
 aaVargsf64K(fmt);
 aaMemoryFill(&ho,sizeof(ho),0);
 ho.gid=history->gid;
 aaStringCopy(ho.role,role);
 aaStringCopyf(ho.content,"%s",str64k.buf);
 aaMemoryCopy(&history->the_histo[history->count],sizeof(_histo),&ho);
 //aaDebugf("historyPush %-3i gid=%-5i %-12s  , %s",history->count,ho.gid,role,str64k.buf);
 history->count++;
 history->gid++;
 return RET_YES;
 }



 B historyGet                          (_history*history,N index,_histo*histo)
 {
 //B ret;
 if(index>=history->count) { return RET_BOUNDS; }
 aaMemoryCopy(histo,sizeof(_histo),&history->the_histo[index]);
 ///aaDebugf("r=[%s] d=[%s]",histo->role,histo->content);
 return RET_YES;
 }




 B historyDump                         (_history*history)
 {
 N k;
// aaDebugf(" ");
 aaDebugf("historyx`========");
 ///aaDebugf("%s========",__func__);
 for(k=0;k<history->count;k++)
  {
  ///aaDebugf("k=%i/%i",k,history->count);
  aaDebugf("%-2i/%2i %-5u %-12s %s",k,history->count,history->the_histo[k].gid,history->the_histo[k].role,history->the_histo[k].content);
  }
 //aaDebugf(" ");
 return RET_YES;
 }


/*-----------------------------------------------------------------------*/

 B claudeNew                           (_claude*claude)
 {
 aaMemoryFill(claude,sizeof(_claude),0);
 claude->magic=aaHPP(claudeNew);
 claude->stage=1000;
 return RET_YES;
 }



 B claudeDelete                        (_claude*claude)
 {
 if(claude==NULL) { return RET_MISSINGPARM; }
 if(claude->magic!=aaHPP(claudeNew)) { return RET_NOTINITIALIZED; }
 aaDynbufDestroy(claude->debu.handle);
 downloadDelete(&claude->del);
 aaMemoryFill(claude,sizeof(_claude),0);
 return RET_YES;
 }





 B claudeYield                         (_claude*claude)
 {
 B ret;
 H go,to;
 N k;
 _textreader trd;
 B cft[_128K];
 H li,bytes;
 B zbuf[_128K];
 B cmd[_64K];

 _histo ho;

 if(claude==NULL) { return RET_MISSINGPARM; }
 if(claude->magic!=aaHPP(claudeNew)) { return RET_NOTINITIALIZED; }
 go=0;
 to=4; // zartx
 while(1)
  {
  go++;
  if(go>to) { break; }
  switch(claude->stage)
   {
   case 1000:
   claude->stage=1100;
   break;


   case 1100:
   if((ret=aaDynbufCreate(&claude->debu.handle))!=YES) { oops; }
   aaDynbufStatus(claude->debu.handle,&claude->debu.status);
   #if 1
   historyInit(&claude->hist);
   historyPush(&claude->hist,"user","my name is Ashod");
   historyPush(&claude->hist,"assistant","hi.");
   /*
   historyPush(&claude->hist,"user","I recently broke up with my girlfriend");
   historyPush(&claude->hist,"assistant","sorry to hear that.");
   historyPush(&claude->hist,"user","she always shuts down when we need to have a talk, what does it mean");
   historyPush(&claude->hist,"assistant","whar do you think it means?");
   */

   ///historyPush(&claude->hist,"user","how are you ?");
   #else
   historyInit(&claude->hist);
   historyPush(&claude->hist,"user","hi");
   #endif
   downloadNew(&claude->del,200,"api.anthropic.com",443);
   claude->stage=1200;
   break;



   case 1200:
   downloadYield(&claude->del,43);
   if(claude->del.call.status.is_ready!=YES) { break; }
   if(claude->del.jtid!=200) { break; }
   aaDebugf("connected     %s, with %i bytes queued",claude->del.call.status.host,claude->del.i_que.status.bytes);
   claude->is_ready=YES;
   claude->is_success=NO;
   claude->is_prompt=YES;
   claude->stage=1300;
   break;



   case 1300:
   ///claude->is_prompt=YES;
   break;


   case 1400:
   claude->is_prompt=NO;
   claude->is_ready=YES;
   claude->is_success=NO;
   aaDynbufReset(claude->debu.handle);
   aaDynbufAppendfEx(claude->debu.handle,"{");
 //aaDynbufAppendfEx(claude->debu.handle,"`model`:`claude-sonnet-4-6`,");
 //aaDynbufAppendfEx(claude->debu.handle,"`model`:`claude-opus-4-6`,");
 //aaDynbufAppendfEx(claude->debu.handle,"`model`:`claude-opus-4-6`,");
  // aaDynbufAppendfEx(claude->debu.handle,"`model`:`claude-haiku-4-5`,");
   aaDynbufAppendfEx(claude->debu.handle,"`model`:`claude-opus-4-7`,");
   aaDynbufAppendfEx(claude->debu.handle,"`max_tokens`:50000,");
   //aaDynbufAppendfEx(claude->debu.handle,"`speed`:`fast`,");
   //aaDynbufAppendfEx(claude->debu.handle,"`effort`:`low`,");
   //aaDynbufAppendfEx(claude->debu.handle,"`stream`:true,");
   aaDynbufAppendfEx(claude->debu.handle,"`system`:`only use english characters in your response, never use unicode, never use escape characters or line feeds, never use quotes, apostrophes etc`,");
   aaDynbufAppendfEx(claude->debu.handle,"`messages`:");
   aaDynbufAppendfEx(claude->debu.handle,"[");
   for(k=0;k<claude->hist.count;k++)
    {
    aaDynbufAppendfEx(claude->debu.handle,"{");
    aaDynbufAppendKeyStr(claude->debu.handle,1,"role",claude->hist.the_histo[k].role);
    aaDynbufAppendKeyStr(claude->debu.handle,0,"content",claude->hist.the_histo[k].content);
    ///aaDebugf("k=%i [%s] [%s]",k,claude->hist.the_histo[k].role,claude->hist.the_histo[k].content);
    aaDynbufAppendfEx(claude->debu.handle,"}");
    if((k+1)<claude->hist.count) { aaDynbufAppendfEx(claude->debu.handle,","); }
    }
   aaDynbufAppendfEx(claude->debu.handle,"]");
   aaDynbufAppendfEx(claude->debu.handle,"}");
   aaDynbufStatus(claude->debu.handle,&claude->debu.status);
///   aaDebugf("got her line=%i",__LINE__);
   //aaDebugf("%i bhtes",claude->debu.status.bytes_used);
   claude->debu.status.mem[claude->debu.status.bytes_used]=0;

   aaStringNull(cmd);
   aaStringAppendf(cmd,"POST /v1/messages HTTP/1.1\r\n");
   aaStringAppendf(cmd,"Host: %s\r\n",claude->del.host);
   aaStringAppendf(cmd,"x-api-key: %s\r\n",CLAUDE_KEY);
   aaStringAppendf(cmd,"anthropic-version: 2023-06-01\r\n");
   aaStringAppendf(cmd,"content-type: application/json\r\n");
   aaStringAppendf(cmd,"content-length: %i\r\n",claude->debu.status.bytes_used);
   aaStringAppendf(cmd,"\r\n");
   ///aaDebugf("got her line=%i",__LINE__);

      //aaDebugf("about to historyDumpz a!!!!!!!s");
     //historyDump(&claude->hist);

//   aaDebugf("requesred prebytes=%i", claude->del.i_que.status.bytes);
   if((ret=downloadRequest(&claude->del,"%s",cmd))!=YES) { oops; }
   //aaDebugf("got her line=%i",__LINE__);
   aaNetTcpCallWrite(claude->del.call.handle,claude->debu.status.bytes_used,claude->debu.status.mem);
   aaNetTcpCallStatus(claude->del.call.handle,&claude->del.call.status);
   //aaDebugf("Kallwrite %i",claude->debu.status.bytes_used);
   //aaDebugf("%s",claude->debu.status.mem);
   //aaLog(-555,"%s",claude->debu.status.mem);
   #if 0
   if((ret=aaJsonToTextReaderQuick(claude->debu.status.bytes_used,claude->debu.status.mem,&trd))!=YES) { oops; }
   aaDebugf("about to dump claudeMessage()");
   if(1) aaTextReaderDump(&trd,aaTextReaderProc);
   aaTextReaderDelete(&trd);
   //aaDebugf("dump done");
   //claude->is_getting=YES;
   //aaStringCopyf(claude->query,"%s",str64k.buf);
   //claude->is_success=YES;
   #endif
   //aaDebugf("dl stage=%i",claude->del.stage);
   claude->stage=1500;
   break;



   case 1500:
   downloadYield(&claude->del,43);
   if(claude->del.is_complete!=YES) { break; }
   ///if(claude->is_prompt==YES) { break; }
   bytes=claude->del.i_que.status.bytes;
   //aaDebugf("1500 bytes = %i %u",bytes,aaMathRand32(0,20));
   if(bytes==0) { break; }
   //aaDebugf("1500 bytes = %i",bytes);
   if(bytes>0)
     {
     if((ret=downloadRead(&claude->del,bytes,zbuf))!=YES) { oops; }
     zbuf[bytes]=0;
     //aaDebugf("bytes=%i",bytes);
     //aaDebugf("zbuf=%s",zbuf);
     //aaLog(-555,"#A: %i %s",bytes,zbuf);
     //aaDebugf("#A: %i %s",bytes,zbuf);
     aaDebugf(" ");
     if((ret=aaJsonToTextReaderQuick(bytes,zbuf,&trd))!=YES) { oops; }
     if(0)  aaTextReaderDump(&trd,aaTextReaderProc);
     if((ret=aaTextReaderLineFind(&trd,0,&li,cft,"role:"))!=YES) { aaDebugf("%s",cft); oops; }
     aaStringUnQuote(cft,0,0);
     aaStringReplaceString(cft,0,"\\\"",0,"\"",1,YES,cft);
     //aaDebugf("ttrole=%s",cft);
     if((ret=aaTextReaderLineFind(&trd,0,&li,cft,"content[0].text:"))!=YES) { aaDebugf("%s",cft); oops; }
     aaStringUnQuote(cft,0,0);
     aaStringReplaceString(cft,0,"\\\"",0,"\"",1,YES,cft);
     ///aaDebugf("ctxt=%s",cft);
     aaTextReaderDelete(&trd);
     ///aaDebugf("min-1 %i = %s %s",claude->hist.count,ho.role,ho.content);

     if((ret=historyGet(&claude->hist,claude->hist.count-1,&ho))!=YES) { oops; }
      //aaDebugf("mole=role = %s",ho.role);
      //aaDebugf("mole=cont = %s",ho.content);
      //aaDebugf("cft=%s",cft);
     #if 1
     if(aaStringICompare(ho.role,"assistant",0)==YES)
      {
      //aaDebugf("a");
      historyPush(&claude->hist,"user","%s",cft);
      //aaDebugf("about to historyDumpz as");
  //   historyDump(&claude->hist);
     //if((ret=historyGet(&claude->hist,claude->hist.count-1,&ho))!=YES) { oops; }
     //aaDebugf("min-1 %s = %s %s",ho.role,ho.content);
      }
     else
      {
      //aaDebugf("n");
      historyPush(&claude->hist,"assistant","%s",cft);
      //aaDebugf("about to historyDumpz bb");
//     historyDump(&claude->hist);
     //if((ret=historyGet(&claude->hist,claude->hist.count-1,&ho))!=YES) { oops; }
     //aaDebugf("min-1 %s = %s %s",ho.role,ho.content);
      }
      #endif
      aaStringCopy(claude->response,cft);
///     aaDebugf("min-1 %i = %s %s",claude->hist.count,ho.role,ho.content);
//     historyPush(&claude->hist,"assistant","%s",cft);
   //  aaDebugf("about to historyDumpz");
  //   historyDump(&claude->hist);

  //   historyPush(&claude->hist,"user","I am so bored, tell me something interesting");
//  aaDebugf("pushig %s",claude->query);

     //historyPush(&claude->hist,"user","%s",claude->query);
     ///aaDebugf("dumpisszzng ==============");
        //historyDump(&claude->hist);
     //if((ret=historyGet(&claude->hist,claude->hist.count-1,&ho))!=YES) { oops; }
     //aaDebugf("min-1 %s = %s",ho.role,ho.content);
     //aaNetTcpCallWritef(gootra->cu.handle,"\r\n");

  //   aaNetTcpCallWritef(claude->del.call.handle,"\r\n");
//     aaNetTcpCallWritef(claude->del.call.handle,"\r\n");
     //aaNetTcpCallStatus(claude->del.call.handle,&claude->del.call.status);
     claude->is_success=YES;
     claude->is_prompt=YES;
     claude->stage=1300;
     break;
     }
    #if 0
    if(claude->hist.count>0)
     {
     //aaDebugf("#B cft=%s",cft);
     historyPush(&claude->hist,"assistant","%s",cft);
     historyDump(&claude->hist);
     claude->stage=2000;
     break;
     }
    #endif
    oof;
   aaDebugf("#C");
   claude->del.is_complete=0;
   break;
   }
  }
 return RET_YES;
 }




 B claudeQuery                         (_claude*claude,VP fmt,...)
 {
 aaVargsf64K(fmt);
 if(claude==NULL) { return RET_MISSINGPARM; }
 if(claude->magic!=aaHPP(claudeNew)) { return RET_NOTINITIALIZED; }
 if(claude->is_prompt!=YES) { return RET_NOTREADY; }
 if(claude->stage!=1300) aaNote(0,"css=%i",claude->stage);
 aaStringCopyf(claude->query,"%s",str64k.buf);
 historyPush(&claude->hist,"user","%s",claude->query);
 //aaDebugf("query pushed and fin");
 // historyDump(&claude->hist);
 // aaDebugf("---=----------=======-");
 claude->is_prompt=NO;
 claude->is_ready=YES;
 claude->is_success=NO;
 claude->stage=1400;
 claude->response[0]=0;
 return RET_YES;
 }


/*-----------------------------------------------------------------------*/


 B aaDynbufAppendfEx                   (H handle,VP fmt,...)
 {
 aaVargsf256K(fmt);
 aaStringReplaceString(str256k.buf,0,"`",1,"\"",1,YES,str256k.buf);
 return(aaDynbufAppendf(handle,"%s",str256k.buf));
 }



 B aaDynbufAppendKeyStr                (H handle,B appendcoma,VP key,VP fmt,...)
 {
 B ret;
 aaVargsf256K(fmt);
 if(appendcoma)  {  ret=aaDynbufAppendfEx(handle,"`%s`:`%s`,",key,str256k.buf);  }
 else            {  ret=aaDynbufAppendfEx(handle,"`%s`:`%s`",key,str256k.buf);   }
 if(ret!=YES) { oops; }
 return ret;
 }



/*-----------------------------------------------------------------------*/


 B gootraNew                           (_gootra*gootra)
 {
 if(gootra==NULL) { return RET_MISSINGPARM; }
 aaMemoryFill(gootra,sizeof(_gootra),0);
 gootra->magic=aaHPP(gootraNew);
 aaQueCreate(&gootra->i_txt_que.handle);
 aaQueStatus(gootra->i_txt_que.handle,&gootra->i_txt_que.status);
 aaQueCreate(&gootra->o_txt_que.handle);
 aaQueStatus(gootra->o_txt_que.handle,&gootra->o_txt_que.status);
 return RET_YES;
 }




 B gootraDelete                        (_gootra*gootra)
 {
 if(gootra==NULL) { return RET_MISSINGPARM; }
 if(gootra->magic!=aaHPP(gootraNew)) { return RET_NOTINITIALIZED; }
 if(gootra->i_txt_que.handle)  {  aaQueDestroy(gootra->i_txt_que.handle);  }
 if(gootra->o_txt_que.handle)  {  aaQueDestroy(gootra->o_txt_que.handle);  }
 //if(gootra->cu.handle!=0)     {  aaNetTcpCallDestroy(gootra->cu.handle);  }
 if(gootra->cux[0].handle!=0)     {  aaNetTcpCallDestroy(gootra->cux[0].handle);  }
 if(gootra->cux[1].handle!=0)     {  aaNetTcpCallDestroy(gootra->cux[1].handle);  }
 aaMemoryFill(gootra,sizeof(_gootra),0);
 return RET_YES;
 }




 B gootraRequest                       (_gootra*gootra,VP slang,VP dlang,VP fmt,...)
 {
 B ret;
 _babelpkt bpkt;
 aaVargsf32K(fmt);
 if(gootra==NULL) { return RET_MISSINGPARM; }
 if(gootra->magic!=aaHPP(gootraNew)) { return RET_NOTINITIALIZED; }
 aaMemoryFill(&bpkt,sizeof(bpkt),0);
 aaStringCopyf(bpkt.s_lang,"%s",slang);
 aaStringCopyf(bpkt.d_lang,"%s",dlang);
 aaStringCopyf(bpkt.a_text,"%s",str32k.buf);
 if(aaStringICompare(bpkt.s_lang,bpkt.d_lang,0)==YES)
  {
  //aaDebugf("SAME!!!!!! %s %s",bpkt.s_lang,bpkt.d_lang);
  if((ret=aaQueWrite(gootra->i_txt_que.handle,sizeof(bpkt),&bpkt))!=YES) { oops; }
  aaQueStatus(gootra->i_txt_que.handle,&gootra->i_txt_que.status);
  ///aaMemoryCopy(&gootra->bab_pkt,sizeof(_babelpkt),&bpkt);
  gootra->stage=430;
  return RET_YES;
  }
 if((ret=aaQueWrite(gootra->i_txt_que.handle,sizeof(bpkt),&bpkt))!=YES) { oops; }
 aaQueStatus(gootra->i_txt_que.handle,&gootra->i_txt_que.status);
 return RET_YES;
 }





 B gootraRead                          (_gootra*gootra,_babelpkt*babelpkt)
 {
 B ret;
 _babelpkt t2t_pkt;
 if(gootra==NULL) { return RET_MISSINGPARM; }
 if(gootra->magic!=aaHPP(gootraNew)) { return RET_NOTINITIALIZED; }
 aaQueStatus(gootra->o_txt_que.handle,&gootra->o_txt_que.status);
 if((ret=aaQueRead(gootra->o_txt_que.handle,sizeof(t2t_pkt),&t2t_pkt))!=YES)
  {
  if(ret==RET_BOUNDS) { ret=RET_NOTREADY; }
  return ret;
  }
 aaQueStatus(gootra->o_txt_que.handle,&gootra->o_txt_que.status);
 aaMemoryCopy(babelpkt,sizeof(_babelpkt),&t2t_pkt);
 return RET_YES;
 }





 B gootraYield                         (_gootra*gootra)
 {
 B ret;
 H go,to;
 _babelpkt bpkt;
 _babelpkt t2t_pkt;
 H sl,chars;
 B smode;
 B cmd[_4K];
 B bod[_4K];
 B buf[_8K];
 B str[_8K];
 H poses[2];
 H posl;
 B ch;
 Z cnt;

 if(gootra==NULL) { return RET_MISSINGPARM; }
 if(gootra->magic!=aaHPP(gootraNew)) { return RET_NOTINITIALIZED; }
 go=0;
 to=3; // zartx
 while(1)
  {
  go++;
  if(go>to) { break; }

  if(gootra->stage>20)
   {
   if(gootra->cux[0].handle)
   if((ret=aaNetTcpCallStatus(gootra->cux[0].handle,&gootra->cux[0].status))!=YES) { oops; }
   if(gootra->cux[1].handle)
   if((ret=aaNetTcpCallStatus(gootra->cux[1].handle,&gootra->cux[1].status))!=YES) { oops; }
   }


  //if(aaMathRand32(0,230)==0)   {   aaDebugf("%I64d goostage=%i",aaMsRunning(),gootra->stage);   }

  switch(gootra->stage)
   {
   case 0:
   gootra->stage=20;
   break;

   case 20:
   gootra->xi=0;
   if((ret=aaNetTcpCallCreate(&gootra->cux[gootra->xi].handle,0,0,GOOT_HOST,0,443,1))!=YES) { oops; }
   if((ret=aaNetTcpCallStatus(gootra->cux[gootra->xi].handle,&gootra->cux[gootra->xi].status))!=YES) { oops; }

   gootra->xi=1;
   if((ret=aaNetTcpCallCreate(&gootra->cux[gootra->xi].handle,0,0,GOOT_HOST,0,443,1))!=YES) { oops; }
   if((ret=aaNetTcpCallStatus(gootra->cux[gootra->xi].handle,&gootra->cux[gootra->xi].status))!=YES) { oops; }
   gootra->stage=40;
   break;

   case 40:
   gootra->xi=0;
   if((ret=aaNetTcpCallStatus(gootra->cux[gootra->xi].handle,&gootra->cux[gootra->xi].status))!=YES) { oops; }
   gootra->xi=1;
   if((ret=aaNetTcpCallStatus(gootra->cux[gootra->xi].handle,&gootra->cux[gootra->xi].status))!=YES) { oops; }
   //aaDebugf("all goo made");
   gootra->stage=430;
   break;


   case 430:
   //aaDebugf("done 430");
   go=10;
   gootra->stage=90;
   break;

   case 440:
   //aaDebugf("cool");
   gootra->stage=441;
   break;

   case 441:
   break;

   //case 0:   gootra->stage=90;   break;


   case 90:
   //case 270:
   aaQueStatus(gootra->i_txt_que.handle,&gootra->i_txt_que.status);
   if((ret=aaQuePeek(gootra->i_txt_que.handle,0,sizeof(bpkt),&bpkt))!=YES)  {   if(ret!=RET_BOUNDS) { oops; }    break;    }
   //aaDebugf("ggootra s=%s d=%s",bpkt.s_lang,bpkt.d_lang);
   //aaStringCopy(bpkt.d_text,bpkt.a_text);
   if(aaStringICompare(bpkt.s_lang,bpkt.d_lang,0)==YES)
    {
///!!!    aaDebugf("same Peek %s:%s a=%s ",bpkt.s_lang,bpkt.d_lang,bpkt.a_text);
    if((ret=aaQueRead(gootra->i_txt_que.handle,sizeof(bpkt),&bpkt))!=YES) { oops; }
    aaStringCopy(bpkt.c_text,bpkt.a_text);
    aaStringCopy(bpkt.d_text,bpkt.a_text);
    if((ret=aaQueWrite(gootra->o_txt_que.handle,sizeof(bpkt),&bpkt))!=YES) { oops; }
    aaQueStatus(gootra->o_txt_que.handle,&gootra->o_txt_que.status);
    aaQueStatus(gootra->i_txt_que.handle,&gootra->i_txt_que.status);
    gootra->stage=430;;
    //aaDebugf("!!");
//    oof;
    break;
    }
   //if(gootra->stage==90) {   gootra->stage=100; }
   //else                  {   gootra->stage=130; }
   gootra->stage=130;
   break;


   case 100:
   oof;
   #if 0
   gootra->xi^=1;
   aaDebugf("%I64d creating call to %s on xi=%i",aaMsRunning(),GOOT_HOST,gootra->xi);
   if((ret=aaNetTcpCallCreate(&gootra->cux[gootra->xi].handle,0,0,GOOT_HOST,0,443,1))!=YES) { oops; }
     gootra->xi^=1; // use the prev connected one
     #endif
    gootra->xi=0;
   gootra->stage=130;
   break;



   case 130:
   if((ret=aaNetTcpCallStatus(gootra->cux[gootra->xi].handle,&gootra->cux[gootra->xi].status))!=YES) { oops; }
   if(gootra->cux[gootra->xi].status.is_ready!=YES) { break; }
   ///else oof;
   //aaDebugf("goog on xi=%i ready",gootra->xi);
   aaQueStatus(gootra->i_txt_que.handle,&gootra->i_txt_que.status);
   //aaDebugf("%I64d connected to gootra cu.h=%i idx=%i sesh=%x",aaMsRunning(),gootra->cu.handle,gootra->cu.status.index,gootra->cu.status.session);
   gootra->stage=150;
   break;



   case 150:
   //aaLog(-555,"aaaa");
   //aaDebugf("go o150");
   ///if(1) aaLog(-555,"line=%i isrdy=%i, cbl=%i cbr=%i que rcv=%i itq.bytes=%i",__LINE__,gootra->cu.status.is_ready,gootra->cu.status.is_closed_by_local,gootra->cu.status.is_closed_by_remote,gootra->cu.status.rcve_bytes);
   aaNetTcpCallStatus(gootra->cux[gootra->xi].handle,&gootra->cux[gootra->xi].status);
   //aaLog(-555,"bbb");
   //aaDebugf("goo que rcv=%i itq.bytes=%i ",gootra->cu.status.rcve_bytes,gootra->i_txt_que.status.bytes);
   if((ret=aaQueRead(gootra->i_txt_que.handle,sizeof(bpkt),&bpkt))==RET_BOUNDS)
    {
    if(0) aaDebugf("line=%i isrdy=%i, cbl=%i cbr=%i que rcv=%i itq.bytes=%i",__LINE__,gootra->cux[gootra->xi].status.is_ready,gootra->cux[gootra->xi].status.is_closed_by_local,gootra->cux[gootra->xi].status.is_closed_by_remote,gootra->cux[gootra->xi].status.rcve_bytes);
    break;
    }
   if(ret!=RET_YES) { oops; }
   //if(1) aaDebugf("line=%i isrdy=%i, cbl=%i cbr=%i que rcv=%i itq.bytes=%i",__LINE__,gootra->cu.status.is_ready,gootra->cu.status.is_closed_by_local,gootra->cu.status.is_closed_by_remote,gootra->cu.status.rcve_bytes);
   aaQueStatus(gootra->i_txt_que.handle,&gootra->i_txt_que.status);
   //if(1) aaLog(-555,"line=%i isrdy=%i, cbl=%i cbr=%i",__LINE__,gootra->cu.status.is_ready,gootra->cu.status.is_closed_by_local,gootra->cu.status.is_closed_by_remote);
   urlEncode(bpkt.a_text,0,&sl,bod);
   //if(1) aaLog(-555,"line=%i isrdy=%i, cbl=%i cbr=%i",__LINE__,gootra->cu.status.is_ready,gootra->cu.status.is_closed_by_local,gootra->cu.status.is_closed_by_remote);
   aaStringCopyf(bpkt.b_text,"%s",bod);

   aaStringNull(cmd);
   aaStringAppendf(cmd,"GET https://%s/translate_a/single?client=gtx&sl=%s&tl=%s&dt=t&q=%s\r\n",GOOT_HOST,bpkt.s_lang,bpkt.d_lang,bod);
   //aaStringAppendf(cmd,"Host: %s\r\n",GOOT_HOST);
   ///aaStringAppendf(cmd,"connection: keep-alive\r\n");
   aaStringAppendf(cmd,"accept: */*\r\n");
   aaStringAppendf(cmd,"accept-language: en-US,en;q=0.9\r\n");
   aaStringAppendf(cmd,"origin: https://venkateeshh.github.io\r\n");
   aaStringAppendf(cmd,"priority: u=1, i\r\n");
   aaStringAppendf(cmd,"referer: https://venkateeshh.github.io/\r\n");
   aaStringAppendf(cmd,"sec-ch-ua: \"Chromium\";v=\"124\", \"Google Chrome\";v=\"124\", \"Not-A.Brand\";v=\"99\"\r\n");
   aaStringAppendf(cmd,"sec-ch-ua-mobile: ?0\r\n");
   aaStringAppendf(cmd,"sec-ch-ua-platform: \"Windows\"\r\n");
   aaStringAppendf(cmd,"sec-fetch-dest: empty\r\n");
   aaStringAppendf(cmd,"sec-fetch-mode: cors\r\n");
   aaStringAppendf(cmd,"sec-fetch-site: cross-site\r\n");
   aaStringAppendf(cmd,"x-client-data: CJS2yQEIpLbJAQipncoBCNrsygEIlqHLAQiFoM0BGPbJzQE=");
   aaStringAppendf(cmd,"\r\n");
   aaNetTcpCallWritef(gootra->cux[gootra->xi].handle,"%s",cmd);
   aaMemoryCopy(&gootra->bab_pkt,sizeof(_babelpkt),&bpkt);
   ///aaLog(-555,"%I64d made request",aaMsRunning());
   //if(1)  { aaDebugf("bod=%s",bod); aaDebugf("bod=%s",bpkt.a_text);    }
   //aaDebugf("sent req");
   //if(1) aaLog(-555,"line=%i isrdy=%i, cbl=%i cbr=%i",__LINE__,gootra->cu.status.is_ready,gootra->cu.status.is_closed_by_local,gootra->cu.status.is_closed_by_remote);
   gootra->hi=0;
   gootra->stage=180;
   break;



   case 180:
   aaNetTcpCallStatus(gootra->cux[gootra->xi].handle,&gootra->cux[gootra->xi].status);
   if(aaNetTcpCallStringRead(gootra->cux[gootra->xi].handle,&chars,&smode,sizeof(buf),buf)!=YES)  { break; }
   buf[chars]=NULL_CHAR;
   if(chars!=0)
    {
    //aaDebugf("%I64d x[%i] %s",aaMsRunning(),gootra->hi,buf);
    if(gootra->hi<30&&1)
     {
     //if(0) aaDebugf("xz[%i] %s",gootra->hi,buf);
     }
    gootra->hi++;
    break;
    }
   gootra->stage=200;
   break;



   case 200:
   aaNetTcpCallStatus(gootra->cux[gootra->xi].handle,&gootra->cux[gootra->xi].status);
   if(gootra->cux[gootra->xi].status.is_closed)
    {
    ///aaDebugf("goo xi=%i is closed",gootra->xi);
    ///aaDebugf("%I64d %I64d lie=%i closed, rcve=%i",aa_cycle,aaMsRunning(),__LINE__,gootra->cu.status.rcve_bytes);
    /*
    H goget=gootra->cu.status.rcve_bytes;
    if(goget>0)
     {
     aaNetTcpCallRead(gootra->cu.handle,goget,buf);
     buf[goget]=0;
     aaDebugf("goget %i %s",goget,buf);
     }
     */
    }
   if(aaNetTcpCallStringRead(gootra->cux[gootra->xi].handle,&chars,&smode,sizeof(buf),buf)!=YES)
    {
    ///aaDebugf("########");
    ///aaDebugf("%I64d %I64d lie=%i closed, rcve=%i chars=%i",aa_cycle,aaMsRunning(),__LINE__,gootra->cu.status.rcve_bytes,chars);
    ///aaDebugf("%s",buf);
    if(gootra->cux[gootra->xi].status.is_closed&&gootra->cux[gootra->xi].status.rcve_bytes>0)
     {
     aaNetTcpCallRead(gootra->cux[gootra->xi].handle,gootra->cux[gootra->xi].status.rcve_bytes,buf);
     buf[gootra->cux[gootra->xi].status.rcve_bytes]=0;
     aaStringFindChar(buf,0,&poses[0],DQUOTE_CHAR,YES,0,YES);
     aaStringFindChar(buf,0,&poses[1],DQUOTE_CHAR,YES,1,YES);
     posl=poses[1]-poses[0];
     aaStringDeleteChars(buf,0,0,poses[0]+1);
     buf[posl]=0;
     while(1)
      {
      aaStringLastCharGet(buf,0,&ch);
      if(ch!=DQUOTE_CHAR) { break; }
      aaStringLastCharSet(buf,0,0,1);
      }
     aaStringCopy(gootra->bab_pkt.c_text,buf);
     cnt=utfEscape((CP)str,sizeof(str),(CP)buf,0);
     aaStringLen(gootra->bab_pkt.a_text,(HP)&gootra->bab_pkt.a_len);
     aaStringLen(gootra->bab_pkt.b_text,(HP)&gootra->bab_pkt.b_len);
     gootra->bab_pkt.c_len=utfStrlen((CP)gootra->bab_pkt.c_text);
     gootra->bab_pkt.d_len=cnt;
     aaStringCopyf(gootra->bab_pkt.d_text,"%s",str);
     if(cnt) {}
     aaMemoryCopy(&t2t_pkt,sizeof(_babelpkt),&gootra->bab_pkt);//gootra->bab_pkt,sizeof(_babelpkt),&bpkt);
     aaQueWrite(gootra->o_txt_que.handle,sizeof(t2t_pkt),&t2t_pkt);
     aaQueStatus(gootra->o_txt_que.handle,&gootra->o_txt_que.status);
     ///aaDebugf("sending to goo \"%s\"",t2t_pkt.d_text);

     #if 1
     aaMemoryFill(&gootra->bab_pkt,sizeof(t2t_pkt),0);
     //gootra->xi^=1;
     //aaDebugf("destroy active %i",gootra->xi);
     if((ret=aaNetTcpCallDestroy(gootra->cux[gootra->xi].handle))!=YES) { oops; }
     if((ret=aaNetTcpCallCreate(&gootra->cux[gootra->xi].handle,0,0,GOOT_HOST,0,443,1))!=YES) { oops; }
     ///aaDebugf("%I64d fini goot,destroy and recreated on xi=%i",aaMsRunning(),gootra->xi);
     gootra->xi^=1;
     ///aaDebugf("goo %i now active",gootra->xi);
     go=3;
     gootra->stage=130;


     #else
     aaQueStatus(gootra->i_txt_que.handle,&gootra->i_txt_que.status);
     aaDebugf("about to recall, i_txt_que=%i",gootra->i_txt_que.status.bytes);
     aaQueDiscard(gootra->i_txt_que.handle,F32);
     aaQueStatus(gootra->i_txt_que.handle,&gootra->i_txt_que.status);
     //aaNetTcpCallWritef(gootra->cu.handle,"\r\n\r\n");
     //aaNetTcpCallWritef(gootra->cu.handle,"\r\n");
     aaMemoryFill(&gootra->bab_pkt,sizeof(gootra->bab_pkt),0);
//     aaLog(-555,"%I64d fini gootzzz",aaMsRunning());
     gootra->stage=130;
     go=3;
     #endif
     break;
     }
    break;
    }
   else
    {
    aaDebugf("closed=%i",gootra->cux[gootra->xi].status.is_closed);
    aaDebugf("is %s",buf);
    }
   if(chars<_2K)  {  oof;    aaDebugf("b) %-4i %i [%s]",chars,smode,buf);    }
   else           {  oof;    aaDebugf("$$ %-4i %i [%s]",chars,smode,buf);     }
   break;

   case 240:
   gootra->stage=250;
   break;
   }
  }

 return RET_YES;
 }



/*-----------------------------------------------------------------------*/




 B appStart                            (V)
 {
 B ret;
 _size s1;
 _rect r1;
 N fs;
 B txt[_128K];

 aaMemoryFill(&app,sizeof(_app),0);
 app.magic=aaHPP(appStart);
 app.border=8;
 aaDebugfPrefix(".,;");
 aaFocusToDbg(0);
 if(1) { aaDebugf("DBGVIEWCLEAR"); }
 if((ret=aaInfoGet(&app.info,F32))!=YES)     { oops; }

 aaStringCopyf(app.tree_dir,"%stree",app.info.sys_path.current_dir);
 if(0)
  {
  if(1) { if((ret=aaFileFolderTreeDelete(app.tree_dir,1,16,YES))!=YES) { oops; } }
  if(1) { if((ret=aaFileFolderTreeCreate(app.tree_dir,1,16))!=YES) { oops; } }
  aaQuit();
  return RET_YES;
  }

 aaMemoryStatus(&app.mem_status);
 app.tray_icon_ms=aaMsRunning();

 aaSizeSet(&s1,640,400);
 if((ret=aaSurfaceCreate(&app.canvas.handle,&s1))!=YES) { oops; }
 if((ret=aaSurfaceVisualize(app.canvas.handle,YES-1,0))!=YES) { oops; }
 if((ret=aaSurfaceIconSetUsingResource(app.canvas.handle,1000,0))!=YES) { }
 aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
 fs=36;
 if((ret=aaFontCreate(&app.font[0].handle,"consolas",0,fs,158,0,0,1,0))!=YES) { oops; }
 aaFontStatus(app.font[0].handle,&app.font[0].status);
 fs=23;
 if((ret=aaFontCreate(&app.font[1].handle,"consolas",0,fs,128,0,0,1,0))!=YES) { oops; }
 aaFontStatus(app.font[1].handle,&app.font[1].status);
 aaRectSet(&r1,640,100,app.canvas.status.size.w,app.canvas.status.size.h);
 if((ret=aaSurfaceTraySet(app.canvas.handle,1000+(app.tray_icon_index%2),"%s %s",app.canvas.status.title,DEV_VERSION))!=YES) { oops; }
 aaSurfaceTitleSet(app.canvas.handle,"%s",app.info.sys_info.product_name);
 aaSurfaceRectSet(app.canvas.handle,&r1);
 aaSurfaceFillFrame(app.canvas.handle,0,2,&col_cyan[21],&col_pastelblue[23]);
 aaSurfaceFocus(app.canvas.handle);
 if(0)  {  aaSurfaceTransparencySet(app.canvas.handle,128,0);  }
 aaSurfaceOnTop(app.canvas.handle,0);
 aaSurfaceShow(app.canvas.handle,YES);
 aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
 //aaRectSet(&app.draw_rect,4,4,app.canvas.status.size.w-8,app.canvas.status.size.h-8);
 aaRectSet(&app.draw_rect,app.border,app.border,app.canvas.status.size.w-(app.border*2),app.canvas.status.size.h-(app.border*2));
 aaNetStatus(&app.ns);
 aaQueCreate(&app.vk_que.handle);
 aaQueStatus(app.vk_que.handle,&app.vk_que.status);
 aaDisplayInfoToString(&app.info.display_info,txt);
 if(0) { aaLog(-555,"%s",txt); }
 stunnerNew(&app.stunner,STUN_THIS_HOST);
 if((ret=aaNetWebsocketServerNew(&app.the_server,0,8082,SERVER_MAX_CALLS))!=YES) { oops; aaQuit(); }
 aaQueCreate(&app.server_chat_que.handle);
 aaQueStatus(app.server_chat_que.handle,&app.server_chat_que.status);
 #if 0
 if(1) odeoOpen(&app.r_odeo,1);
 if(1) odeoOpen(&app.p_odeo,0);
 #endif
 aaSurfaceOnTop(app.canvas.handle,1);
 aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
 aaSurfaceOnTop(app.canvas.handle,0);
 aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
 aaDebugf("appStart");
 return RET_YES;
 }




 B appStop                             (V)
 {
 if(app.magic!=aaHPP(appStart)) { return RET_NOTINITIALIZED; }
 if(app.canvas.handle)          { aaSurfaceDestroy(app.canvas.handle); }
 if(app.font[0].handle)         { aaFontDestroy(app.font[0].handle); }
 if(app.font[1].handle)         { aaFontDestroy(app.font[1].handle); }
 if(app.vk_que.handle)          { aaQueDestroy(app.vk_que.handle); }
 if(app.stunner.magic)          { stunnerDelete(&app.stunner); }
 if(app.the_server.magic)       { aaNetWebsocketServerDelete(&app.the_server); }
 if(app.server_chat_que.handle) { aaQueDestroy(app.server_chat_que.handle); }
  #if 0
 odeoClose(&app.r_odeo);
 odeoClose(&app.p_odeo);
 #endif
 aaFocusToCodeBlocks();
 return RET_YES;
 }





 B appQuit                             (V)
 {
 if(app.magic!=aaHPP(appStart)) { return RET_NOTINITIALIZED; }
 if(app.quit_stage==0) { app.quit_stage=1; }
 return RET_YES;
 }





 B appDraw                             (V)
 {
 aaSurfaceUpdateAreaAdd(app.canvas.handle,&app.draw_rect,1);
 aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
 return RET_YES;
 }




 V appVkeyYield                        (V)
 {
 H vk;
 _veekay veekay;
 B out[_8K];

 if(aaInputStateGet(&app.is)!=YES) { return; }
 aaStringNull(out);
 for(vk=0;vk<256;vk++)
  {
  if(app.is.vkey_state[vk]!=app.prev_vk_state[vk])
   {
   if(app.is.vkey_state[vk]!=0)
    {
    veekay.vk=vk;
    veekay.state=app.is.vkey_state[vk];
    if(veekay.state==1)
     {
     app.held_vk_ms[vk]=aaMsRunning();
     }
    aaMemoryCopy(&veekay.is,sizeof(app.is),&app.is);
    aaQueWrite(app.vk_que.handle,sizeof(veekay),&veekay);
    aaQueStatus(app.vk_que.handle,&app.vk_que.status);
    }
   app.prev_vk_state[vk]=app.is.vkey_state[vk];
   }
  }
 }




 B appVkeyGet                          (_veekay*veek)
 {
 B ret;
 if((ret=aaQueRead(app.vk_que.handle,sizeof(_veekay),veek))!=YES) { return ret; }
 aaQueStatus(app.vk_que.handle,&app.vk_que.status);
 veek->ms=aaMsRunning()-app.held_vk_ms[veek->vk];
 return RET_YES;
 }





 B appLabel                            (H line,VP fmt,...)
 {
 H fs,maxl;
 _cord c1;
 _rect r1;

 aaVargsf32K(fmt);
 fs=app.font[1].status.size.h;
 maxl=app.canvas.status.size.h/fs;
 if(line>=maxl) { return RET_YES; }
 aaCordSet(&c1,0,0+(line*fs));
 aaRectSet(&r1,(app.border>>1),c1.y+(app.border>>1),app.canvas.status.size.w-(app.border*1),fs);//-(app.border>>1));
 aaCordAdjust(&c1,app.border,(app.border>>1));//(app.border>>1));
// aaSurfaceClipperSet(app.canvas.handle,&r1);
 aaSurfaceFill(app.canvas.handle,&r1,&col_gray[24+((line%2)*4)]);
 aaSurfacePrintf(app.canvas.handle,&c1,app.font[1].handle,&col_gray[3],0,"%s",str32k.buf);
// aaSurfaceClipperSet(app.canvas.handle,0);
 aaSurfaceUpdateAreaAdd(app.canvas.handle,&r1,0);
 ///aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
 //aaDebugf("#@#########");
 return RET_YES;
 }







 B appYield                            (V)
 {
 B ret;
 Q el;
 B ir;
 _rect r1;
 _size s1;
 H i;

 if(app.magic!=aaHPP(appStart)) { return RET_NOTINITIALIZED; }
 if(aa_cycle==30)
  {
  aaSurfaceFocus(app.canvas.handle);
  aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
  }

 switch(app.quit_stage)
  {
  case 0:
  if(1&&aa_is_esc)               { appQuit(); }
  if(0&&aa_msrunning>aaSecs(10)) { appQuit(); }
  break;
  case 1:  app.quit_stage=2;  break;
  case 2:  return RET_NO;
  }

 if(aaYield(APP_SPEED)!=YES) {  return RET_NO;  }

 if(aaHz(3)&&1)
  {
  appLabel(0,"aa_cycle=%-8I64d aa_stage=%-6i  aa_msrunning=%-11I64u ",aa_cycle,aa_stage,aa_msrunning);
  appLabel(1,"  curcpu=%-5.2f     avgcpu=%-5.2f",aa_curcpuload,aa_avgcpuload);
  appLabel(2,"  curpro=%-5.2f     avgpro=%-5.2f",aa_curproload,aa_avgproload);
  appLabel(3,"   curhz=%-7.1f    askhz=%-8.1f       ",aa_curhz,aa_askhz);
  appLabel(4,"     ");
  appDraw();
  }


 stunnerYield(&app.stunner,1);
 for(i=0;i<1;i++)
  {
  if(serverProcessor()!=YES) { break; }
  }
 //odeoYield(&app.p_odeo);
 //odeoYield(&app.r_odeo);


 aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
 if(1&&aaHz(0.3))  {  aaNetStatus(&app.ns);  }
 if(1&&aaHz(0.4))  {  aaMemoryStatus(&app.mem_status); }

 if(app.canvas.status.is_systray)
  {
  if((el=aa_msrunning-app.tray_icon_ms)>=500)
   {
   app.tray_icon_index++;
   if((ret=aaSurfaceTraySet(app.canvas.handle,1000+(app.tray_icon_index%2),"%s %s",app.canvas.status.title,DEV_VERSION))!=YES) { oops; }
   app.tray_icon_ms=aa_msrunning;
   if(aa_display_change_counter)
    {
    if((ret=aaInfoGet(&app.info,F32))!=YES) { oops; }
    aaSizeSet(&s1,app.canvas.status.size.w,app.canvas.status.size.h);
    aaRectSet(&r1,app.info.display_info.tray_rect.x-s1.w-4,app.info.display_info.tray_rect.y-s1.h-4,s1.w,s1.h);
    aaSurfaceRectSet(app.canvas.handle,&r1);
    aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
    aa_display_change_counter=0;
    }
   }
  if(aaSurfaceIsTrayClicked(app.canvas.handle,0,&ir)==RET_YES)
   {
   if((ret=aaSurfaceTrayClickClear(app.canvas.handle))!=YES) { oops; }
   if(ir)
    {
    aaSurfaceOnTop(app.canvas.handle,(app.canvas.status.is_top^1));
    }
   else
    {
    aaSurfaceShow(app.canvas.handle,(B)(app.canvas.status.is_shown^1));
    aaSurfaceFocus(app.canvas.handle);
    }
   aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
   }
  }

 if(app.canvas.status.is_focus!=app.prev_focus)
  {
  //aaDebugf("foc=%i prev=%i",app.canvas.status.is_focus,app.prev_focus);
  app.prev_focus^=1;
  if(app.canvas.status.is_focus) { aaSurfaceFillFrame(app.canvas.handle,0,4,&col_cyan[23],0); }
  else                           { aaSurfaceFillFrame(app.canvas.handle,0,4,&col_red[31],0); }
  aaSurfaceUpdateAreaAdd(app.canvas.handle,0,0);
  }

 aaSurfaceUpdate(app.canvas.handle);
 aaSurfaceStatus(app.canvas.handle,&app.canvas.status);
 appVkeyYield();
 return RET_YES;
 }





/*-----------------------------------------------------------------------*/




 V aaMain                              (V)
 {
 appStart();
 while(appYield()==YES)
  {
  switch(aa_stage)
   {
   case 0:
   aaStageSet(200);
   break;


   case 200:
   break;
   }
  }
 appStop();
 }








