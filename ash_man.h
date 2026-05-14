/*-----------------------------------------------------------------------*/
 #pragma once
 #ifndef INC_ASH_MAN_H
 #define INC_ASH_MAN_H
 #define PUB                           extern
 #ifdef __cplusplus
 PUB "C" {
 #endif
/*-----------------------------------------------------------------------*/
 #include "aa.h"
/*-----------------------------------------------------------------------*/
 #define DEV_VERSION                   "1.02"
 #define APP_SPEED                     350
 #define SERVER_MAX_CALLS              512
/*-----------------------------------------------------------------------*/
 #define STUN_HOST                     "stun.l.google.com"
 #define STUN_THIS_HOST                "naikapa.online"
 #define TWILL_SIP_HOST                "sip.twilio.com"
 #define TWILL_SIP_DOMAIN              "hidden"
 #define TWILL_SIP_USER                "100"
 #define TWILL_SIP_PASS                "hidden"
 #define TWILL_SIP_USER_AGENT          "hidden"
 #define GOOT_HOST                     "translate.googleapis.com"
 //#define DEEP_KEY                    "hidden"
 #define DEEP_KEY                      "hidden"
 #define FISH_KEY                      "hidden"
 #define CLAUDE_KEY                    "hidden"
// #define CLAUDE_KEY                    "hidden"
 #define GROKX_KEY                     "hidden"
 #define ASSEMBLY_AI_KEY               "hidden"
/*-----------------------------------------------------------------------*/

 B aaTextReaderProc                    (_textreader*textreader,H li,H chars,VP txt);

/*-----------------------------------------------------------------------*/

 B urlEncode                           (VP str,H chars,HP ochars,VP obuf);

/*-----------------------------------------------------------------------*/

 #define isUtf(c)                      (((c)&0xC0)!=0x80)

 Z utfSeqlen                           (CP s);
 Z utfToucs                            (u32*dest,Z sz,CP src,Z srcsz);
 Z utfToutf8                           (CP dest,Z sz,u32*src,Z srcsz);
 Z utfWcToUtf8                         (CP dest,u32 ch);
 Z utfOffset                           (CP str,Z charnum);
 Z utfCharnum                          (CP s,Z offset);
 u32 utfNextChar                       (CP s,ZP i);
 V utfInc                              (CP s,ZP i);
 V utfDec                              (CP s,ZP i);
 Z utfReadEscapeSequence               (CP str,u32*dest);
 Z utfEscapeWchar                      (CP buf,Z sz,Y ch);
 Z utfUnescape                         (CP buf,Z sz,CP src);
 Z utfEscape                           (CP buf,Z sz,CP src,Z escq);
 Z utfStrlen                           (CP s);
 Z utfIsLocaleUtf8                     (CP locale);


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
 B host[129];
 W port;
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



 B downloadNew                         (_download*download,H jtid,VP host,W port);
 B downloadDelete                      (_download*download);
 B downloadYield                       (_download*download,H ita);
 B downloadRequest                     (_download*download,VP fmt,...);
 B downloadRead                        (_download*download,H bytes,VP data);


/*-----------------------------------------------------------------------*/

 structure
 {
 H magic;
 H stage;
 B is_finished;
 B is_success;
 B is_failure;
 B this_host[129];
 _udpunit udp[1];
 _dnsunit dns;
 H dns_index;
 _stununit stun;
 B dot[129];
 Q ms;
 B public_dot[129];
 B naikapa_dot[129];
 }
 _stunner;


 B stunnerNew                          (_stunner*stunner,VP thishost);
 B stunnerDelete                       (_stunner*stunner);
 B stunnerYield                        (_stunner*stunner,H ita);


/*-----------------------------------------------------------------------*/

 structure
 {
 H call_handle;
 N call_index;
 H call_number;
 H call_session;
 H phaz;
 H stag;
 _queunit que_inp;
 _queunit que_out;
 }
 _servercalldata;


 B serverPktWrite                      (B oc,B ff,H bytes,VP data);
 B serverPktWritef                     (B oc,B ff,VP fmt,...);
 B serverPktRead                       (_websockethdr*wockhdr,VP wockdata);
 B serverProcessor                     (V);

 B serverChatWritef                    (VP fmt,...);
 B serverChatProg                      (H ci,_servercalldata*tscd);


/*-----------------------------------------------------------------------*/


 structure
 {
 B type[17];
 B value[257];
 H token_count;
 _offlen token_offlen[32];
 B token[32][129];
 }
 _sdp;


 B aaSdpParse                          (_sdp*sdp,H bytes,VP data);


/*-----------------------------------------------------------------------*/


 #define VOIP_FRAME_SIZE               160
 #define VOIP_ALAW                     0
 #define VOIP_ULAW                     1
 #define VOIP_CODEC                    VOIP_ALAW


 structure
 {
 Y cc:4;              // CSRC count
 Y x:1;               // header extension flag
 Y p:1;               // padding flag
 Y version:2;         // protocol version
 Y pt:7;              // payload type
 Y m:1;               // marker bit
 Y seq:16;            // sequence number
 Y timestamp;
 Y ssrc;
 }
 _rtpheader;


/*-----------------------------------------------------------------------*/


 structure
 {
 B event_id:6;
 B reserved:1;
 B end_bit:1;
 B volume:6;
 B unused:2;
 W duration;
 }
 _dtmfheader;


/*-----------------------------------------------------------------------*/


 #define SIP_MSGTYPE_RESPONSE          1
 #define SIP_MSGTYPE_FIELD             2
 #define SIP_MSGTYPE_CONTENT           3


 structure
 {
 B is_failed;
 B is_success;
 H code;
 H version[2];
 }
 _sipresult;


 structure
 {
 B is_failed;
 B is_success;
 B field[65];
 H data_bytes;
 B data[_2K];
 }
 _sipheader;




 structure
 {
 H magic;
 H stage;
 B is_ready;
 B is_ulaw;
 //B is_bye_pending;
 B server_host[129];
 W server_port;
 _tcpcallunit call;
 _udpunit udx[1];
 H exp_rem_ip;
 B user[129];
 B pass[129];
 B domain[129];
 B invite[129];
 H my_branch;
 H cseq_counter;
 B call_id[129];
 B user_agent[129];
 B needs_auth;
 B auth_nonce[513];
 B auth_cnonce[513];
 B auth_opaque[513];
 B auth_response[513];
 B ok_to[513];
 B ok_via[513];
 B ok_contact[513];
 H reader_stage;
 B is_msg_ready;
 H msg_lines;
 H res_code;
 B msg_type[128];
 _offlen msg_offlen[128];
 B msg_buffer[_32K];
 H content_length;
 H content_done;
 }
 _sip;


 B aaNetSipResultReadFromString        (_sipresult*sipresult,H bytes,VP str);
 B aaNetSipHeaderReadFromString        (_sipheader*sipheader,H bytes,VP str);

 B sip_MsgClear                        (_sip*sip,B doauth);
 B sip_Reader                          (_sip*sip,H ita);

 B sip_Register                        (_sip*sip);
 B sip_Invite                          (_sip*sip);
 B sip_Ack                             (_sip*sip);

 B sip_Bye                             (_sip*sip);

 B sipNew                              (_sip*sip,B useulaw,VP host,W port);
 B sipDelete                           (_sip*sip);
 B sipLineRead                         (_sip*sip,H line,HP bytes,VP buf);
 B sipYield                            (_sip*sip,H ita);


/*-----------------------------------------------------------------------*/


 #define PHONE_R_INPUT                 0,0
 #define PHONE_W_INPUT                 1,0
 #define PHONE_R_OUTPUT                0,1
 #define PHONE_W_OUTPUT                1,1

 structure
 {
 H magic;
 H stage;
 B name[129];
 B numb[129];
 B dest[129];
 B is_ulaw;
 _sip sip;
 _queunit i_que;
 _queunit o_que;
 H know_ssrc_in:1;
 H know_ssrc_out:1;
 H know_initial_seq_in:1;
 H know_last_seq_in:1;
 H know_initial_seq_out:1;
 H know_next_seq_out:1;
 H know_last_adr_in:1;
 H know_reserved:25;
 N ssrc_in;
 N ssrc_out;
 H initial_timestamp_in;
 N initial_seq_in;
 N last_seq_in;
 Q total_chunks_in;
 N initial_seq_out;
 N next_seq_out;
 Q total_chunks_out;
 _netadr last_adr_in;
 H generated_blocks;
 H drops,bads;
 Q ticker_base;
 G ticker_time;
 //Q last_ms_out;
 //Q last_ms_in;
 B doogi[20];
 _queunit dtmf_i_que;
 _queunit dtmf_o_que;
// _vad vad;
H askips,bskips;
 }
 _phone;


 B phoneNew                            (_phone*phone,B isulaw,VP fmt,...);
 B phoneDelete                         (_phone*phone);
 B phoneDtmfRead                       (_phone*phone,BP tone);
 B phoneDtmfWrite                      (_phone*phone,B tone);
 B phoneIO                             (_phone*phone,B isw,B iso,H bytes,VP data);
 B phoneYieldRead                      (_phone*phone);
 B phoneYieldWrite                     (_phone*phone);
 B phoneYield                          (_phone*phone,H ita);

/*-----------------------------------------------------------------------*/

 D swapDouble                          (D val);
 G swap64                              (G val);

/*-----------------------------------------------------------------------*/

 structure
 {
 H magic;
 _memoryunit mun;
 }
 _msgpack;


 B msgpackNew                          (_msgpack*msgpack);
 B msgpackDelete                       (_msgpack*msgpack);
 B msgpackReset                        (_msgpack*msgpack);
 B msgpackAppend                       (_msgpack*msgpack,H bytes,VP buf);
 B msgpackAppendByte                   (_msgpack*msgpack,B val);
 B msgpackAppendNil                    (_msgpack*msgpack);
 B msgpackAppendBool                   (_msgpack*msgpack,B val);
 B msgpackAppendInt                    (_msgpack*msgpack,H size,H val);
 B msgpackAppendBin                    (_msgpack*msgpack,H size,H bytes,VP buf);
 B msgpackAppendMap                    (_msgpack*msgpack,H count);
 B msgpackAppendArray                  (_msgpack*msgpack,H count);
 B msgpackAppendFixStr                 (_msgpack*msgpack,VP fmt,...);
 B msgpackAppendStr8                   (_msgpack*msgpack,VP fmt,...);
 B msgpackAppendStr16                  (_msgpack*msgpack,VP fmt,...);
 B msgpackAppendDouble                 (_msgpack*msgpack,D val);
 B msgpackAppendFloat                  (_msgpack*msgpack,F val);

/*-----------------------------------------------------------------------*/

 E{
 MPCAT_FIXINT=0x01, MPCAT_FIXMAP, MPCAT_FIXARRAY,
 MPCAT_FIXSTR,      MPCAT_NIL,    MPCAT_BOOL,
 MPCAT_BIN,         MPCAT_EXT,    MPCAT_FLOAT,
 MPCAT_UINT,        MPCAT_INT,    MPCAT_FIXEXT,
 MPCAT_STR,         MPCAT_ARRAY,  MPCAT_MAP,
 MPCAT_NEGFIXINT};



 structure
 {
 B diz[65];
 H cat;
 H cmd;
 H pos;
 H size;
 H plus;
 H more;
 H tl;
 B text[65];
 Q ms;
 }
 _fishcode;


 structure
 {
 H magic;
 H stage;
 B key[129];
 _websocketclient wsc;
 _websockethdr wsh;
 _msgpack msgpack;
 BP payload;
 IP sam;
 _queunit que;
 H man_phaze;
 H man_pos;
 H man_ib;
 _fishcode code[100];
 H code_count;
 B is_ready;
 }
 _fishwok;


 B fishwokNew                          (_fishwok*fishwok,VP key);
 B fishwokDelete                       (_fishwok*fishwok);
 B fishwokReference                    (_fishwok*fishwok,H vid,H len,VP mem,VP fmt,...);
 B fishwokWritef                       (_fishwok*fishwok,VP fmt,...);
 B fishwokFlush                        (_fishwok*fishwok);
 B fishwokYield                        (_fishwok*fishwok);

/*-----------------------------------------------------------------------*/

 #define DEEP_MAX_WORDS                64
 #define DEEP_MAX_CHANNELS             2


 structure
 {
 B word[129];
 D start;
 D end;
 D confidence;
 B pword[129];
 }
 _deepword;



 structure
 {
 B type[129];
 D duration;
 D start;
 B is_final;
 B speech_final;
 B from_finalize;
 B meta_request_id[129];
 B meta_model_info_name[65];
 B meta_model_info_version[33];
 B meta_model_info_arch[33];
 B meta_model_uuid[129];
 B chan_alt_transcript[_4K];
 D chan_alt_confidence;
 H chan_alt_count;
 B chan_alt_word_map[DEEP_MAX_WORDS];
 H chan_alt_word_count[DEEP_MAX_CHANNELS];
 _deepword chan_alt_words[DEEP_MAX_CHANNELS][DEEP_MAX_WORDS];
 }
 _deepvoice;



 structure
 {
 H magic;
 H stage;
 B key[129];
 _websocketclient wsc;
 _websockethdr wsh;
 BP zz_data;
 _queunit que;
 _deepvoice voice;
 H deep_wix;
 D deep_start;
 }
 _deep;


 B deepNew                             (_deep*deep,VP key);
 B deepDelete                          (_deep*deep);
 B deepWrite                           (_deep*deep,H len,VP mem);
 B deepFlush                           (_deep*deep);
 B deepYield                           (_deep*deep);
 B deepGather                          (_deep*deep,_textreader*textreader);


/*-----------------------------------------------------------------------*/

 structure
 {
 H gid;
 B role[65];
 B content[_4K];
 }
 _histo;


 structure
 {
 H magic;
 _histo the_histo[250];
 N count;
 H gid;
 }
 _history;


 B historyInit                         (_history*history);
 B historyPop                          (_history*history,_histo*histo);
 B historyPush                         (_history*history,VP role,VP fmt,...);
 B historyGet                          (_history*history,N index,_histo*histo);
 B historyDump                         (_history*history);


/*-----------------------------------------------------------------------*/



 structure
 {
 H magic;
 H stage;
 B is_ready;
 B is_prompt;
 B is_success;
 H phaze;
 _download del;
 _history hist;
 _dynbufunit debu;
 B query[_1K];
 B response[_2K];
 }
 _claude;


 B claudeNew                           (_claude*claude);
 B claudeDelete                        (_claude*claude);
 B claudeYield                         (_claude*claude);
 B claudeQuery                         (_claude*claude,VP fmt,...);


/*-----------------------------------------------------------------------*/

 structure
 {
 B s_lang[33];
 B d_lang[33];
 Z a_len;
 Z b_len;
 Z c_len;
 Z d_len;
 B a_text[_1K];
 B b_text[_1K];
 B c_text[_1K];
 B d_text[_1K];
 }
 _babelpkt;


/*-----------------------------------------------------------------------*/

 B aaDynbufAppendfEx                   (H handle,VP fmt,...);
 B aaDynbufAppendKeyStr                (H handle,B appendcoma,VP key,VP fmt,...);


/*-----------------------------------------------------------------------*/

 structure
 {
 H magic;
 H stage;
 //_tcpcallunit cu;
 _tcpcallunit cux[2];
 H xi;
 _queunit i_txt_que;
 _queunit o_txt_que;
 H hi;
 Q ms;
 _babelpkt bab_pkt;
 }
 _gootra;



 B gootraNew                           (_gootra*gootra);
 B gootraDelete                        (_gootra*gootra);
 B gootraRequest                       (_gootra*gootra,VP slang,VP dlang,VP fmt,...);
 B gootraRead                          (_gootra*gootra,_babelpkt*babelpkt);
 B gootraYield                         (_gootra*gootra);



/*-----------------------------------------------------------------------*/


 structure
 {
 H vk;
 C state;
 Q ms;
 _inputstate is;
 }
 _veekay;


/*-----------------------------------------------------------------------*/


 structure
 {
 H magic;
 H quit_stage;
 H border;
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
 B tree_dir[513];
 _stunner stunner;
 _websocketserver the_server;
 _servercalldata server_calldata[SERVER_MAX_CALLS];
 _queunit server_chat_que;
 }
 _app;


 B appStart                            (V);
 B appStop                             (V);
 B appQuit                             (V);
 B appDraw                             (V);
 V appVkeyYield                        (V);
 B appVkeyGet                          (_veekay*veek);
 B appLabel                            (H line,VP fmt,...);
 B appYield                            (V);



/*-----------------------------------------------------------------------*/
 PUB _app                              app;
/*-----------------------------------------------------------------------*/

/*-----------------------------------------------------------------------*/
 #endif
/*-----------------------------------------------------------------------*/
 #ifdef __cplusplus
 }
 #endif




