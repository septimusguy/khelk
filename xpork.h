/*-----------------------------------------------------------------------*/
 #pragma once
 #ifndef INC_XPORK_H
 #define INC_XPORK_H
 #define PUB                           extern
 #ifdef __cplusplus
 PUB "C" {
 #endif
/*-----------------------------------------------------------------------*/
 #include "aa.h"
/*-----------------------------------------------------------------------*/
 #define DEV_VERSION                   "1.01"
 #define APP_SPEED                     250
/*-----------------------------------------------------------------------*/

 B aaTextReaderProc                    (_textreader*textreader,H li,H chars,VP txt);

/*-----------------------------------------------------------------------*/


 structure
 {
 H vk;
 C state;
 Q ms;
 _inputstate is;
 }
 _veekay;


 structure
 {
 H magic;
 H quit_stage;
 _info info;
 _memorystatus mem_status;
 _surfaceunit canvas;
 B prev_focus;
 H tray_icon_index;
 Q tray_icon_ms;
 _fontunit font[4];
 _netstatus ns;
 _queunit vk_que;
 _inputstate is;
 Q held_vk_ms[256];
 C prev_vk_state[256];
 _rect draw_rect;
 }
 _app;


 B appStart                            (V);
 B appStop                             (V);
 B appQuit                             (V);
 B appDraw                             (V);
 V appVkeyYield                        (V);
 B appVkeyGet                          (_veekay*veek);
 B appYield                            (V);

/*-----------------------------------------------------------------------*/

 structure
 {
 H magic;
 B is_finished;
 H result_count;
 H header_count;
 _httpresult result;
 _httpheader header[128];
 }
 _httpinfo;


 B httpInfoInit                        (_httpinfo*httpinfo);
 B httpInfoResultAdd                   (_httpinfo*httpinfo,_httpresult*httpresult);
 B httpInfoHeaderAdd                   (_httpinfo*httpinfo,_httpheader*httpheader);

/*-----------------------------------------------------------------------*/



 structure
 {
 H magic;
 H stage;
 H jtid;
 B is_complete;
 B link[_1K];
 _url url;
 B ext[129];
 _tcpcallunit call;
 _httpinfo http_info;
 B is_chunked;
 B is_content_length;
 B content_type[129];
 B location[_2K];
 H chunk_size;
 H chunk_done;
 N content_length;
 N content_done;
 _queunit i_que;
 }
 _download;



 B downloadNew                         (_download*download,H jtid,VP fmt,...);
 B downloadDelete                      (_download*download);
 B downloadYield                       (_download*download,H ita);
 B downloadRead                        (_download*download,H bytes,VP data);



/*-----------------------------------------------------------------------*/
 PUB _app                              app;
/*-----------------------------------------------------------------------*/

/*-----------------------------------------------------------------------*/
 #endif
/*-----------------------------------------------------------------------*/
 #ifdef __cplusplus
 }
 #endif




