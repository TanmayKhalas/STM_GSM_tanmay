///*
// * fsm.h
// *
// *  Created on: Jun 24, 2024
// *      Author: tanmay.khalas
// */
//
////#ifndef INC_FSM_H_
////#define INC_FSM_H_
//
//#include "common_define.h"
//#include "Typedef.h"
//
//
//#define MAXIMUM_BUF_SIZE 				8*1024
//#define UART_COONECTION_CHECK 			"AT"
//#define GSM_SIGNAL_STRENGTH 			"AT+CSQ"
//#define GSM_IEMI_NUMBER_CMD				"AT+CGSN"
//
//
//#define SET_NETWORK_TYPE_CMD 			"AT+SAPBR=3,1,CONTYPE,"
//#define SET_APN_CMD 					"AT+SAPBR=3,1,APN,"
//#define OPEN_BEARER_CMD					"AT+SAPBR=1,1"
//#define QUERY_BEARER_CMD				"AT+SAPBR=2,1"
//#define INIT_HTTP_CONNECT				"AT+HTTPINIT"
//#define OPEN_BEARER_PROFILE_IDENTIFIER  "AT+HTTPPARA=CID,1"
//#define CONFIGURE_HTTP_SERVER_CMD       "AT+HTTPPARA="
//#define SERVER_ADDR                     "URL,http://www.google.com"
//#define HTTP_ACTION_CMD 				"AT+HTTPACTION="
//#define GET_REQ_VALUE   				"0"
//#define POST_REQ_VALUE   				"1"
//#define HTTP_READ_CMD					"AT+HTTPREAD"
//#define ENABLE_HTTPS_CMD				"AT+HTTPSSL=1"
//#define CLOSE_HTTP_CMD					"AT+HTTPTERM"
//
///* HTTP POST SEQUENCE*/
//#define CONFIG_HTTP_CONTENT_TYPE_CMD 	"AT+HTTPPARA=CONTENT,"
//#define CONTENT_TYPE_ARG				"text/plain"
//#define SIZE_OF_DATA_TO_SEND			"10"
//#define SENDING_DATA_TIMEOUT_MS		 	"10000"
//#define HTTTP_DATA_SEND_CMD             "AT+HTTPDATA="
//#define HTTP_DATA_SEND_ARG_VALUE 		SIZE_OF_DATA_TO_SEND","SENDING_DATA_TIMEOUT_MS
//#define END_OF_DATA_STR                     "\0x1A"
//
//#define END_OF_DATA_DECIMAL              0x1A
///*-----------------------------------  RESPONCE MACROS ----------------------------------*/
//#define ERROR_MESSAGE 					"ERROR"
//#define CONNECTION_LOSS					"CLOSE"
//#define COUNT_MS						100U
//#define HTTPS_RESP_DONLOAD				"DOWNLOAD"
//#define HTTP_DATA_VALUE_TO_SEND        	"Hello, HTTPBin!"
//
//
////#define IEMI_NUMBER_RESP 				&g_stGsmResp.iemi_number[0]
////#define SIGNAL_STRENGTH_RESP			&g_stGsmResp.signal_strength[0]
////#define NULL_SP_VAL 					0
//
//#define CC_NULL 						(const u8*)""
//#define RESP_OK  						"OK"
//#define HATTP_ACTION_SUCCESS			",200,"
//
//
//
//#define CLEAR_VALUE 0
//
//#define	RESPONCE_MATCH 				 1U
////#define	CALL_BACK_TYPE 				 2U
//#define	DELAY_TYPE					 3U
//#define	DELAY_AND_CALL_BACK_TYPE	 4U
////#define	SENND_DATA_TO_SERVER		 5U
///////////////////////////////////////////////////////
//#define MQTT_START 			"AT+CIPSTART=TCP,broker.emqx.io,1883"
///***********************************************************************************************************************/
///*--------------------------------------   MQTTT COMAND  ----------------------------------------------------------------/
// ************************************************************************************************************************/
//#define TCP_START 			"AT+CIPSTART=TCP,broker.emqx.io,1883"
//#define CONNECT_OK 			"CONNECT OK"
//#define SEND_CMD_TO_SERVER 	"AT+CIPSEND"
//#define START_SEND_RSP  	">"
//#define MQTT_CONNECT    	"$MQTT_CONNECT"
//#define MQTT_PUBLISH		"$MQTT_PUBLISH"
//#define MQTT_SUBSCRIBE  	"$MQTT_SUBSCRIBE"
//#define MAX_BUFFER_SIZE 	256
//#define MQTT_PING			"$MQTT_PING"
//#define MQTT_PUBLISH_UNSTOP	"$MQTT_PUBLISH"
////#define MQTT_PING_RSP "\0xD0,0x00"
//#define QOS 				0
//#define PACKET_ID 			3824
//#define RETAIN 				0
//#define SUCCESS_FULLY_SEND 	"SEND OK"
//
//#define CLIENTID    		"mqttx_9a2942b6"
////#define USERNAME    		"your_username"
////#define PASSWORD    		"your_password"
//#define KEEPALIVE   		50
//#define BUFERSIZE     		200  // Adjust buffer size as needed
//#define MQTT_VERSION		5
//
//
//
//
///************************************************************************************************************************/
///****************************************			FTP COMAND                  	************************************/
///************************************************************************************************************************/
//#define FTP_CONTROL_CONNECTION        	"AT+CIPSTART=TCP,ftpserver.arastusystems.com,21"
//#define FTP_SEND		 				"AT+CIPSEND"
//
//#define USERNAME_VALUE                  "anonymous"
//#define FTP_CLIENT_USER_NAME_CMD   		"USER pulkit.prajapati"/*USERNAME_VALUE*/
//
//#define FTP_CLIENT_PASSWORD_CMD   		"PASS zMpQ{@K32f9E5s"
//
//#define FTP_PASSIVE_MODE_CMD			"PASV "
//
//#define FILE_NAME_WITH_PATH             "/welcome.msg"
//#define FTP_FILE_DOWNLOAD_CMD 			"RETR /output.bin"
//#define FTP_COMAND_IDENTIFIER_LENGTH 	5 /*($FTP_)*/
//#define FTP_CONNECTION_CLOSE            "AT+CIPCLOSE"
//#define LOGIN_SUCCESSFUL                "Login successful."
//#define FTP_CONNECTION_RESPONCE 		"3.0.3"
//#define FTP_CONNECTION_CLODE 			"CLOSE"
//#define FTP_CHECK_PSWD_RSP              "password"
//#define FTP_RESP_STORE_LOCAION 			0x08020000
///***********************************************************************************************************************/
///*---------------------------------------   GLOBLE USER DEFINE DATA TYPE DEFIATION ------------------------------------*/
///***********************************************************************************************************************/
//typedef enum {
//	RECEIVE_STATE = 1,
//	TRANSMIT_STATE,
//	WAITING_STATE,
//	RX_WAIT,
//	UARTRX_DATA_CHECK,
//} uart_opr_state;
//
//
//
//
//typedef struct {
//	const u8* comand_u8p;
//	const u8* comandArg_u8p;
//	const u8 commandType_u8;
//	const u8 * returnValue_u8p;
//	u8 * importData_vp;
//	u8 (*response_callback)( u8 *response_u8p,u16 length, void* arg);
//	u8 retryCount_u8;
//	u32 timeout_u32;
//}uartTxArg;
//
//typedef struct {
//	u8 connectionType[5];
//	u8 apnName[15];
//	u8 topic_name[5];
//	u8 message[8];
//	u8 mqtt_ping_responce[2];
//}modemConfig;
//
//typedef struct {
//	u32 one_byte_rx_cntr;
//	u32 time_out_counter;
//	u32 dest_timerovrflow_value;
//	u8 	delay_timout 	:1;
//	//u8 response_check :1;
//	u16 delay_timeout_counter;
//	u8 timer_inrtpt_flg :1;
//}timerparm;
//
//typedef struct {
//	//u8 timer_inrtpt_flg :1;
//	u32 ping_counter;
//	u16 mesg_tx_speed;
//	u32 speed_counter;
//	//u32 dest_timerovrflow_value;
//	u8 rsp_timout_flg :1;
//	u8 generate_ping_req_flg :1;
//	u8 send_msg_flg :1;
//	//u18 messag
//}mqtt_param;
//
//typedef struct {
//	u32 rxIndex;
//	u8 uart_tx_command_no;
//	u8 previous_comand_no;
//	u8 tx_complete :1;
//	u8 rx_complete :1;
//	u8 init_rx :1;
//	u8 rx_error_rsp :1;
//	u8 responce_length;
//	u8 error_at_configure;
//	u8 match_count;
//	u8 uart_retry_count;
////	u8 update_100ms :1;
////	u16 count_100ms;
////	u16
//}uartInfo;
//
//typedef struct{
//	u8 apn_name[50];
//	u8 iemi_number[20];
//	u8 signal_strength[15];
//	u8 mqtt_subscribe_rsp[10];
//}gsm_responce;
//
//typedef struct
//{
//		u8 userName[10];
//		u8 userPass[15];
//		u8 filepath[50];
//		u8 ftp_data_connection_cmd[50];
//		//u8 message[8];
//		//u8 mqtt_ping_responce[2];
//}ftp_config;
//
//typedef struct
//{
//	u32 flash_addr;
//	u8 chunk_number;
//	u8 opr_state;
//}flashInfo;
//
//
///***********************************************************************************************************************/
///* -----------------------------------------------   EXTERN VARIABLE DECLARATION ---------------------------------------*/
///***********************************************************************************************************************/
//extern HAL_StatusTypeDef (*uart_tx_fp)(UART_HandleTypeDef *huart,const u8 *pData, u16 Size);
//extern HAL_StatusTypeDef (*uart_rx_fp)(UART_HandleTypeDef *huart, u8 *pData, u16 Size);
//
///***********************************************************************************************************************/
///*------------------------------------------------ 	PRIVATE FUNCTION DECLARATION  --------------------------------------*/
///***********************************************************************************************************************/
//void uart_state_machine(void);
//void publish_message_afer_time();
//void timer_intrupt_handler();
//u8 check_uart_recieved_data(void);
//void clear_memrey_data();
////#endif /* INC_FSM_H_ */
