//
///**********************************************************************************************************************
// * ------------------------------------------- Includes ----------------------------------------------------------------
// ***********************************************************************************************************************/
//#include "stdlib.h"
//
//#include "gsm_fsm.h"
//#include "common_define.h"
//#include "MQTTPacket.h"
//#include "MQTTConnect.h"
//#include "MQTTPublish.h"
//#include "MQTTSubscribe.h"
//
//#include "stm32f2xx_hal_def.h"
//#include "portmacro.h"
//#include "hal/hal_flash.h"
//
//#define RESET_PING_COUNTER  			g_stMqttParam.ping_counter = 0
//#define FTP_DATA_CONNECTION_CMD 		ftpClientConfig.ftp_data_connection_cmd
//#define MAX_IP_PORT_STRING_SIZE 				50
//static void ftp_make_ip_and_port_passive_mode(u8 *response_u8p, u16 length, void* arg);
//static void ftp_copy_data_flash(u8 *response_u8p, u32 length, void* arg);
//static void http_get_responce(u8 *response_u8p, u32 length, void* arg);
//static int isSubstring(const u8 *source, const u8 *substr, u16 source_length, u8 substr_length);
//
//
//
//
//static void ftp_extract_ip_and_port(const u8 *input, u8 *output_str);
//static void uart_send_command(void);
//static void uart_data_error_handler(void);
//static void uartrx_data_handler(void);
//static void set_uart_tx_condition(void);
//
//
//
//static void make_mqtt_cmd(u8 *uart_tx_buffer_u8p, volatile u16 *length_u16p);
//static void uartrx_data_handler(void);
//static void retry_same_command(void);
//
//u8 get_comand_number(const u8  *start);
//u8 *strrfind(const u8 *string, const u8 *find, uint8_t len, size_t find_len);
//void subscribe_data_handler();
//void check_mqtt_ping_rsp();
//void int_to_str(u16 number, u8 *result, u8 base);
//void write_1024bytes_to_flash(uint8_t *srcAddress, uint32_t length, uint32_t dstAddress);
//void temp_flash_data();
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///***********************************************************************************************************************/
///* -----------------------------------------------   EXTERN VARIABLE DECLARATION --------------------------------------*/
///***********************************************************************************************************************/
//
//extern TIM_HandleTypeDef htim6;
//extern UART_HandleTypeDef huart2;
//
///***********************************************************************************************************************/
///*------------------------------------------------ 	GLOBLE VARIABLE DECLARATION  --------------------------------------*/
///***********************************************************************************************************************/
//
//HAL_StatusTypeDef (*uart_tx_fp)(UART_HandleTypeDef *huart,const u8 *pData, uint16_t Size);
//HAL_StatusTypeDef (*uart_rx_fp)(UART_HandleTypeDef *huart, u8 *pData, uint16_t Size);
//
////u8 two_fiv_six  = 257;
//static u8 rx_one_byte;
//static u8 g_arUartTx_u8[50];
//static u8 g_arUartRxFinal[MAXIMUM_BUF_SIZE];
////u8 temp_2D_array[20][MAXIMUM_BUF_SIZE];
////u8 finl_data_length = 0;
//static uart_opr_state gOperState = TRANSMIT_STATE;
//static uartInfo g_stUartInfo;
//static timerparm g_stTimerParam;
//static mqtt_param g_stMqttParam;
//static gsm_responce g_stGsmResp;
//
//static usch32 mqttlib_buffer[MAX_BUFFER_SIZE];
//
//static modemConfig userModemConfig = {
//		.connectionType = "GPRS",
//		.apnName = "airtelgprs.com",
//		.topic_name = "HII\0",
//		.message = "Hello",
//		.mqtt_ping_responce = {0xD0,0x00},
//};
//
//static ftp_config ftpClientConfig = {
//		.userName = "anonymous",
//		.userPass = "guest",
//		.filepath = "/welcome.msg"
//};
//u8 end_of_data = 0x1A;
//static flashInfo g_stFlashInfo;
////u8 count = 256;
////#ifdef PROTOCOL_TYPE
////static uartTxArg g_stMainUartCmdTX[] =
////{
////		{(const u8 *)UART_COONECTION_CHECK,				CC_NULL,			 				RESPONCE_MATCH,  (const u8 *)RESP_OK, NULL, 0 , 2, 4000},
////		{(const u8 *)GSM_SIGNAL_STRENGTH,  				CC_NULL,		 	 				RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.signal_strength,  0,2,8000},			/// CHECK SIGNAL STRENGTH
////		{(const u8 *)GSM_IEMI_NUMBER_CMD,  				CC_NULL,		 	 				RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.iemi_number,      0 ,3,90000 },			/// GET 20 DIGIT IMEI NUMER
////		{(const u8 *)SET_NETWORK_TYPE_CMD,  			userModemConfig.connectionType,		RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// SET CONNECTION TYPE GPRS
////		{(const u8 *)SET_APN_CMD, 		   				userModemConfig.apnName, 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// SET APN
////		{(const u8 *)OPEN_BEARER_CMD,	   				CC_NULL,		 	 				RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// OPEN BEARER
////		{(const u8 *)QUERY_BEARER_CMD,     				CC_NULL,		 	 				RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 80000 }, 			/// QUERY BEARER
////		{(const u8 *)INIT_HTTP_CONNECT,   				CC_NULL,		 	 				RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 0, 80000 },  			/// INIT HTTP CONNECTION
////		{(const u8 *)OPEN_BEARER_PROFILE_IDENTIFIER, 	CC_NULL,		     				RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 }, 			/// SET BEARER PROFILE IDENTIFIER
////		{(const u8 *)CONFIGURE_HTTP_SERVER_CMD,     	(const u8 *)SERVER_ADDR, 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// CONFIGURE HTTP SERVER
////		{(const u8 *)HTTP_ACTION_CMD,               	(const u8 *)GET_REQ_VALUE, 			DELAY_TYPE,  	 (const u8 *)RESP_OK, 0, 0, 2, 100000},			/// HTTP METHOD GET REQUEST
////		{(const u8 *)HTTP_READ_CMD,     				CC_NULL, 		 					DELAY_AND_CALL_BACK_TYPE,	 (const u8 *)RESP_OK, 0, (void*) &http_get_responce, 2, 10000},
////		{(const u8 *)CLOSE_HTTP_CMD, 					CC_NULL,		     				RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 50000 },			/// CLOSE HTTP CONNECTION
//////
////
////				{(const u8 *)UART_COONECTION_CHECK,			CC_NULL,			 			RESPONCE_MATCH,  (const u8 *)RESP_OK, NULL, 0 , 2, 4000},
////				{(const u8 *)GSM_SIGNAL_STRENGTH,  			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.signal_strength,  0,2,8000},			/// CHECK SIGNAL STRENGTH
////				{(const u8 *)GSM_IEMI_NUMBER_CMD,  			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.iemi_number,      0 ,3,90000 },			/// GET 20 DIGIT IMEI NUMER
////				{(const u8 *)SET_NETWORK_TYPE_CMD,  		userModemConfig.connectionType,	RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// SET CONNECTION TYPE GPRS
////				{(const u8 *)SET_APN_CMD, 		   			userModemConfig.apnName, 		RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// SET APN
////				{(const u8 *)OPEN_BEARER_CMD,	   			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// OPEN BEARER
////				{(const u8 *)QUERY_BEARER_CMD,     			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 80000 }, 			/// QUERY BEARER
////				{(const u8 *)MQTT_START, 					CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)CONNECT_OK, 0, 0, 3, 50000 },
////				{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000},
////				{(const u8 *)MQTT_CONNECT, 					userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 50000},
////				{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
////				{(const u8 *)MQTT_PUBLISH, 					userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 50000},
////				//{(const u8 *)MQTT_PING, 					CC_NULL,						RESPONCE_MATCH,  (const u8 *)&userModemConfig.mqtt_ping_responce, 0, 0, 3, 100},
////				{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
////				{(const u8 *)MQTT_SUBSCRIBE, 			    userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 10000},
//////				{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 3000},
//////			    {(const u8 *)MQTT_PUBLISH, 					userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 50000},
////				{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
////				{(const u8 *)MQTT_PING,						CC_NULL,						RESPONCE_MATCH,  (const u8 *)&userModemConfig.mqtt_ping_responce, 0, 0, 3, 100},
////				{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 3000},
////			    {(const u8 *)MQTT_PUBLISH_UNSTOP, 			userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)CONNECTION_LOSS, 0, 0, 3, 50000},
////};
////#endif
//static uartTxArg g_stUartHttpSCmd[] =
//{
//		{(const u8 *)UART_COONECTION_CHECK,				CC_NULL,			 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0 , 2, 4000},
//		{(const u8 *)GSM_SIGNAL_STRENGTH,  				CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.signal_strength,  0,2,8000},			/// CHECK SIGNAL STRENGTH
//		{(const u8 *)GSM_IEMI_NUMBER_CMD,  				CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.iemi_number,      0 ,3,90000 },			/// GET 20 DIGIT IMEI NUMER
//		{(const u8 *)SET_NETWORK_TYPE_CMD,  			userModemConfig.connectionType,	RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// SET CONNECTION TYPE GPRS
//		{(const u8 *)SET_APN_CMD, 		   				userModemConfig.apnName, 		RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// SET APN
//		{(const u8 *)OPEN_BEARER_CMD,	   				CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// OPEN BEARER
//		{(const u8 *)QUERY_BEARER_CMD,     				CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 80000 }, 			/// QUERY BEARER
//		{(const u8 *)INIT_HTTP_CONNECT,   				CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 0, 80000 },  		   /// INIT HTTP CONNECTION
//		{(const u8 *)OPEN_BEARER_PROFILE_IDENTIFIER, 	CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 }, 			/// SET BEARER PROFILE IDENTIFIER
//		{(const u8 *)CONFIGURE_HTTP_SERVER_CMD,     	(const u8 *)SERVER_ADDR, 		RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// CONFIGURE HTTP SERVER
//		{(const u8 *)ENABLE_HTTPS_CMD,					CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// ENABLE_HTTPS_SERVICE
//		{(const u8 *)HTTP_ACTION_CMD,               	(const u8 *)GET_REQ_VALUE, 		DELAY_TYPE,  	 (const u8 *)RESP_OK, 0, 0, 2, 10000 },			/// HTTP METHOD GET REQUEST
//		{(const u8 *)HTTP_READ_CMD,     				CC_NULL, 		 				DELAY_AND_CALL_BACK_TYPE,	 (const u8 *)RESP_OK, 0, (void*) &http_get_responce, 2, 10000},
//		{(const u8 *)CLOSE_HTTP_CMD, 					CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 50000 },			/// CLOSE HTTP CONNECTION
//		//{}
//};
//
//static uartTxArg g_stUartHttpPostCmd[] =
//{
//		{(const u8 *)UART_COONECTION_CHECK,				CC_NULL,			 					RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0 , 2, 4000},
//		{(const u8 *)GSM_SIGNAL_STRENGTH,  				CC_NULL,		 	 					RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.signal_strength,  0,2,8000},			/// CHECK SIGNAL STRENGTH
//		{(const u8 *)GSM_IEMI_NUMBER_CMD,  				CC_NULL,		 	 					RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.iemi_number,      0 ,3,90000 },			/// GET 20 DIGIT IMEI NUMER
//		{(const u8 *)SET_NETWORK_TYPE_CMD,  			userModemConfig.connectionType,			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// SET CONNECTION TYPE GPRS
//		{(const u8 *)SET_APN_CMD, 		   				userModemConfig.apnName, 				RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// SET APN
//		{(const u8 *)OPEN_BEARER_CMD,	   				CC_NULL,		 	 					RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// OPEN BEARER
//		{(const u8 *)QUERY_BEARER_CMD,     				CC_NULL,		 	 					RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 80000 }, 			/// QUERY BEARER
//		{(const u8 *)INIT_HTTP_CONNECT,   				CC_NULL,		 	 					RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 0, 80000 },  			/// INIT HTTP CONNECTION
//		{(const u8 *)OPEN_BEARER_PROFILE_IDENTIFIER, 	CC_NULL,		     					RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 }, 			/// SET BEARER PROFILE IDENTIFIER
//		{(const u8 *)CONFIGURE_HTTP_SERVER_CMD,     	(const u8 *)SERVER_ADDR, 		 		RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// CONFIGURE HTTP SERVER
//		{(const u8 *)CONFIG_HTTP_CONTENT_TYPE_CMD,    	(const u8 *)CONTENT_TYPE_ARG,			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// CONFIGURE HTTP SERVER_1
//		{(const u8 *)HTTTP_DATA_SEND_CMD,    			(const u8 *)HTTP_DATA_SEND_ARG_VALUE, 	RESPONCE_MATCH,  (const u8 *)HTTPS_RESP_DONLOAD, 0, 0, 3, 90000 },/// CONFIGURE HTTP SERVER_2
//		{(const u8 *)HTTP_DATA_VALUE_TO_SEND,    	    (const u8 *)END_OF_DATA_STR, 				RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// CONFIGURE HTTP SERVER
//		{(const u8 *)HTTP_ACTION_CMD,               	(const u8 *)POST_REQ_VALUE, 			DELAY_TYPE,  	 (const u8 *)HATTP_ACTION_SUCCESS, 0, 0, 2, 10000 },			/// HTTP METHOD GET REQUEST
//		{(const u8 *)HTTP_READ_CMD,     				CC_NULL, 		 						DELAY_AND_CALL_BACK_TYPE,	 (const u8 *)RESP_OK, 0, (void*) &http_get_responce, 2, 10000},
//		{(const u8 *)CLOSE_HTTP_CMD, 					CC_NULL,		     					RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 50000 },			/// CLOSE HTTP CONNECTION
//};
//#ifdef MQTT_ENABLE
//static uartTxArg g_stMainUartCmdTX[] =
//{
////		{(const u8 *)UART_COONECTION_CHECK,			CC_NULL,			 			RESPONCE_MATCH,  (const u8 *)RESP_OK, NULL, 0 , 2, 4000},
////		{(const u8 *)GSM_SIGNAL_STRENGTH,  			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.signal_strength,  0,2,8000},			/// CHECK SIGNAL STRENGTH
////		{(const u8 *)GSM_IEMI_NUMBER_CMD,  			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.iemi_number,      0 ,3,90000 },			/// GET 20 DIGIT IMEI NUMER
////		{(const u8 *)SET_NETWORK_TYPE_CMD,  		userModemConfig.connectionType,	RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// SET CONNECTION TYPE GPRS
////		{(const u8 *)SET_APN_CMD, 		   			userModemConfig.apnName, 		RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// SET APN
////		{(const u8 *)OPEN_BEARER_CMD,	   			CC_NULL,		 	 		    RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// OPEN BEARER
////		{(const u8 *)QUERY_BEARER_CMD,     			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 80000 }, 			/// QUERY BEARER
////		{(const u8 *)MQTT_START, 					CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)CONNECT_OK, 0, 0, 3, 50000 },
////		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000},
////		{(const u8 *)MQTT_CONNECT, 					userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 50000},
////		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
////		{(const u8 *)MQTT_PUBLISH, 					userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 50000},
////		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
////		{(const u8 *)MQTT_SUBSCRIBE, 			    userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 50000},
////		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//
//
//
//		{(const u8 *)UART_COONECTION_CHECK,			CC_NULL,			 			RESPONCE_MATCH,  (const u8 *)RESP_OK, NULL, 0 , 2, 4000},
//		{(const u8 *)GSM_SIGNAL_STRENGTH,  			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.signal_strength,  0,2,8000},			/// CHECK SIGNAL STRENGTH
//		{(const u8 *)GSM_IEMI_NUMBER_CMD,  			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.iemi_number,      0 ,3,90000 },			/// GET 20 DIGIT IMEI NUMER
//		{(const u8 *)SET_NETWORK_TYPE_CMD,  		userModemConfig.connectionType,	RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// SET CONNECTION TYPE GPRS
//		{(const u8 *)SET_APN_CMD, 		   			userModemConfig.apnName, 		RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// SET APN
//		{(const u8 *)OPEN_BEARER_CMD,	   			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// OPEN BEARER
//		{(const u8 *)QUERY_BEARER_CMD,     			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 80000 }, 			/// QUERY BEARER
//		{(const u8 *)MQTT_START, 					CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)CONNECT_OK, 0, 0, 3, 50000 },
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000},
//		{(const u8 *)MQTT_CONNECT, 					userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 50000},
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//		{(const u8 *)MQTT_PUBLISH, 					userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 50000},
//		//{(const u8 *)MQTT_PING, 					CC_NULL,						RESPONCE_MATCH,  (const u8 *)&userModemConfig.mqtt_ping_responce, 0, 0, 3, 100},
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//		{(const u8 *)MQTT_SUBSCRIBE, 			    userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 10000},
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 3000},
//		{(const u8 *)MQTT_PUBLISH, 					userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 50000},
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//		{(const u8 *)MQTT_PING,						CC_NULL,						RESPONCE_MATCH,  (const u8 *)&userModemConfig.mqtt_ping_responce, 0, 0, 3, 100},
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 3000},
//		{(const u8 *)MQTT_PUBLISH_UNSTOP, 			userModemConfig.topic_name,		RESPONCE_MATCH,  (const u8 *)CONNECTION_LOSS, 0, 0, 3, 50000},
//
//};
//#endif
//
//static uartTxArg g_stUartTcpCmd[] =
//{
//		{(const u8 *)UART_COONECTION_CHECK,			CC_NULL,			 			RESPONCE_MATCH,  (const u8 *)RESP_OK, NULL, 0 , 2, 4000},
//		{(const u8 *)GSM_SIGNAL_STRENGTH,  			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.signal_strength,  0,2,8000},			/// CHECK SIGNAL STRENGTH
//		{(const u8 *)GSM_IEMI_NUMBER_CMD,  			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.iemi_number,      0 ,3,90000 },			/// GET 20 DIGIT IMEI NUMER
//		{(const u8 *)SET_NETWORK_TYPE_CMD,  		userModemConfig.connectionType,	RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// SET CONNECTION TYPE GPRS
//		{(const u8 *)SET_APN_CMD, 		   			userModemConfig.apnName, 		RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// SET APN
//		{(const u8 *)OPEN_BEARER_CMD,	   			CC_NULL,		 	 		    RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// OPEN BEARER
//		{(const u8 *)QUERY_BEARER_CMD,     			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 80000 }, 			/// QUERY BEARER
//		{(const u8 *)TCP_START, 					CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)CONNECT_OK, 0, 0, 3, 50000 },
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//		//{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//};
//
//
//static uartTxArg g_stMainUartCmdTX[] =
//{
//		{(const u8 *)UART_COONECTION_CHECK,			CC_NULL,			 			RESPONCE_MATCH,  (const u8 *)RESP_OK, NULL, 0 , 2, 4000},
//		{(const u8 *)GSM_SIGNAL_STRENGTH,  			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.signal_strength,  0,2,8000},			/// CHECK SIGNAL STRENGTH
//		{(const u8 *)GSM_IEMI_NUMBER_CMD,  			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, (void*)&g_stGsmResp.iemi_number,      0 ,3,90000 },			/// GET 20 DIGIT IMEI NUMER
//		{(const u8 *)SET_NETWORK_TYPE_CMD,  		userModemConfig.connectionType,	RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// SET CONNECTION TYPE GPRS
//		{(const u8 *)SET_APN_CMD, 		   			userModemConfig.apnName, 		RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 3, 90000 },			/// SET APN
//		{(const u8 *)OPEN_BEARER_CMD,	   			CC_NULL,		 	 		    RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 90000 }, 			/// OPEN BEARER
//		{(const u8 *)QUERY_BEARER_CMD,     			CC_NULL,		 	 			RESPONCE_MATCH,  (const u8 *)RESP_OK, 0, 0, 2, 80000 }, 			/// QUERY BEARER
//		{(const u8 *)FTP_CONTROL_CONNECTION, 		CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)FTP_CONNECTION_RESPONCE , 0, 0, 3, 2000 },
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//		{(const u8 *)FTP_CLIENT_USER_NAME_CMD, 		CC_NULL,						RESPONCE_MATCH,  (const u8 *)FTP_CHECK_PSWD_RSP, 0, 0, 3, 3000},
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//		{(const u8 *)FTP_CLIENT_PASSWORD_CMD, 		CC_NULL,				    	RESPONCE_MATCH,  (const u8 *)LOGIN_SUCCESSFUL, 0, 0, 3, 3000},
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//		{(const u8 *)FTP_PASSIVE_MODE_CMD, 		    CC_NULL,						DELAY_AND_CALL_BACK_TYPE,  (const u8 *)SUCCESS_FULLY_SEND, 0, (void *)&ftp_make_ip_and_port_passive_mode, 3, 3000},
//		{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//		{(const u8 *)FTP_FILE_DOWNLOAD_CMD, 		CC_NULL,	    				RESPONCE_MATCH,  (const u8 *)SUCCESS_FULLY_SEND, 0, 0, 3, 50000},
//		{(const u8 *)FTP_CONNECTION_CLOSE, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)FTP_CONNECTION_CLODE, 0, 0, 3, 50000 },
//		{(const u8 *)FTP_DATA_CONNECTION_CMD, 		CC_NULL,		     			DELAY_AND_CALL_BACK_TYPE,  (const u8 *)SUCCESS_FULLY_SEND, 0,  (void *)&ftp_copy_data_flash, 0, 20000 },
//		//{(const u8 *)SEND_CMD_TO_SERVER, 			CC_NULL,		     			RESPONCE_MATCH,  (const u8 *)START_SEND_RSP, 0, 0, 3, 50000 },
//
//};
//
//
///***********************************************************************************************************************/
///*------------------------------------------------ 	PRIVATE FUNCTION DEFINATION  --------------------------------------*/
///***********************************************************************************************************************/
//void make_mqtt_cmd(u8 *uart_tx_buffer_u8p, volatile u16 *length_u16p)
//{
//	//const u8 properties_data[10] = {0x09,0x11,0x00,0x00,0x00,0x00,0x19,0x00,0x17,0x00};
//	const u8 properties_data[10] = {0x05,0x11,0x00,0x00,0x00,0x00};
//	u16 buffer_len = MAX_BUFFER_SIZE;
//	const u8 ping_data[3] = {0xC0,0x00,0x1A};
//	MQTTPacket_connectData connectData = MQTTPacket_connectData_initializer;
//
//
//	// Set up connection data
//	connectData.clientID.cstring = CLIENTID;
//	//connectData.username.cstring = USERNAME;
//	//connectData.password.cstring = PASSWORD;
//	connectData.keepAliveInterval = KEEPALIVE;
//	connectData.cleansession = 1;
//	connectData.MQTTVersion = (u8)MQTT_VERSION;
//	s32 qos = QOS;          // Quality of Service level
//	usch32 retained = RETAIN;  // Retained message flag
//	us16 packet_id = PACKET_ID;  // Packet identifier
//	usch32 dup = 0;  // Duplicate delivery flag
//	MQTTString topicString = MQTTString_initializer;
//	topicString.cstring = (char *)userModemConfig.topic_name;
//
//	// Serialize the CONNECT packet
//	if(memcmp((const u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p,(const u8*)MQTT_CONNECT,strlen(MQTT_CONNECT)) == 0)
//	{
//		*length_u16p = MQTTSerialize_connect(mqttlib_buffer, BUFERSIZE, &connectData);
//		mqttlib_buffer[*length_u16p] = END_OF_DATA_DECIMAL;
//		*length_u16p += 1;
//
//		if ((u8)connectData.MQTTVersion == 4U)
//		{
//			(void)memcpy(uart_tx_buffer_u8p, mqttlib_buffer, *length_u16p);
//		}
//		else if ((u8)connectData.MQTTVersion == 5U)
//		{
//			u8* temp_dst_addr = uart_tx_buffer_u8p;
//			/// V5 change version value by 5 and add 6 byte of data(PD) 05 11 00 00 00 00 after keep alive time
//			u16 index = 12;
//			(void)memcpy(temp_dst_addr , mqttlib_buffer, index);
//
//			temp_dst_addr = &uart_tx_buffer_u8p[index];
//			(void)memcpy(temp_dst_addr, properties_data, 6);
//
//			temp_dst_addr = &uart_tx_buffer_u8p[index+6U];
//			const u8* temp_src_addr = &mqttlib_buffer[index];
//			u16 temp_size = *length_u16p-index;
//			(void)memcpy(temp_dst_addr, temp_src_addr, temp_size);
//
//
//			uart_tx_buffer_u8p[1] =  32;
//
//			//uart_tx_buffer_u8p[1] =  uart_tx_buffer_u8p[1]+10U-2U;
//			*length_u16p += 6;
//
//		}
//		else
//		{
//			/* do nothing*/
//		}
//	}
//
//	// Serialize the PUBLISH packet
//	else if(memcmp((const u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p,(const u8*)MQTT_PUBLISH,strlen(MQTT_PUBLISH)) ==0)
//	{
//		s32 payloadlen = strlen((char *)userModemConfig.message);
//		*length_u16p = MQTTSerialize_publish(mqttlib_buffer, buffer_len, dup, qos, retained, packet_id, topicString, (unsigned char*)userModemConfig.message, payloadlen);
//		mqttlib_buffer[*length_u16p] = END_OF_DATA_DECIMAL;
//		*length_u16p += 1;
//		if ((u8)connectData.MQTTVersion == 4U)
//		{
//			(void)memcpy(uart_tx_buffer_u8p, mqttlib_buffer, *length_u16p);
//		}
//		else if ((u8)connectData.MQTTVersion == 5U)
//		{
//			u8* temp_dst_addr = uart_tx_buffer_u8p;
//			/* V5 pub add 0(PD) at after topic_name so index value will be calculate from topic name length*/
//			u16 index = 4U + (u16)((u16)(mqttlib_buffer[2] << 8) | (u16)mqttlib_buffer[3]);
//			(void)memcpy(temp_dst_addr , mqttlib_buffer, index);
//
//			uart_tx_buffer_u8p[index] = 0;
//			temp_dst_addr = &uart_tx_buffer_u8p[index+1U];
//			const u8* temp_src_addr = &mqttlib_buffer[index];
//			u16 temp_size = *length_u16p-index;
//			(void)memcpy(temp_dst_addr, temp_src_addr, temp_size);
//
//			uart_tx_buffer_u8p[1] = uart_tx_buffer_u8p[1] + 1U;
//			*length_u16p += 1;
//		}
//		else
//		{
//			/* do nothing*/
//		}
//	}
//
//	// Serialize the SUBSCRIBE packet
//	else if(memcmp((const u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p,(const u8*)MQTT_SUBSCRIBE,strlen(MQTT_SUBSCRIBE)) == 0)
//	{
//		*length_u16p = MQTTSerialize_subscribe(mqttlib_buffer, buffer_len, 0, packet_id, 1, &topicString, &qos);
//		mqttlib_buffer[*length_u16p] = END_OF_DATA_DECIMAL;
//		*length_u16p += 1;
//		if ((u8)connectData.MQTTVersion == 4U)
//		{
//			(void)memcpy(uart_tx_buffer_u8p, mqttlib_buffer, *length_u16p);
//		}
//		else if ((u8)connectData.MQTTVersion == 5U)
//		{
//			 u8* temp_dst_addr = uart_tx_buffer_u8p;
//			/* V5 sub add 0(PD) before topic_name_length so index value is 4 */
//			u16 index = 4;
//			(void)memcpy(temp_dst_addr , mqttlib_buffer, index);
//
//			uart_tx_buffer_u8p[index] = 0;
//			temp_dst_addr = &uart_tx_buffer_u8p[index+1U];
//			const u8* temp_src_addr = &mqttlib_buffer[index];
//			u16 temp_size = *length_u16p-index;
//			(void)memcpy(temp_dst_addr, temp_src_addr, temp_size);
//
//			uart_tx_buffer_u8p[1] = uart_tx_buffer_u8p[1] + 1U;
//			uart_tx_buffer_u8p[2] = 0xC1;
//			uart_tx_buffer_u8p[3] = 0x90;
//			*length_u16p += 1;
//		}
//		else
//		{
//			/* do nothing*/
//		}
//	}
//	//MQTT_PING
//	//0xC0,0x00,0x1A
//	// Serialize the PUBLISH packet
//	else if(memcmp((const u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p,(const u8*)MQTT_PING,strlen(MQTT_PING)) == 0)
//	{
//		(void)memcpy(uart_tx_buffer_u8p, ping_data, sizeof(ping_data));
//		/* 3 bytes of data for ping*/
//		*length_u16p = 3;
//	}
//	else
//	{
//		/* do nothing*/
//	}
//}
//
//u8 check_uart_recieved_data(void)
//{
//	/* do not check recieved data in  ping responce*/
//#ifdef MQTT_ENABLE
//	if(g_stUartInfo.uart_tx_command_no != get_comand_number((const u8*)MQTT_PING))
//	{
//#endif
//		if (isSubstring(g_arUartRxFinal, g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].returnValue_u8p, g_stUartInfo.rxIndex, g_stUartInfo.responce_length) >= 0)
//		{
//        	uartrx_data_handler();
//        	g_stUartInfo.rxIndex = 0;
//        	g_stUartInfo.uart_tx_command_no++;
//        	g_stUartInfo.uart_retry_count = 0;
//        	gOperState = TRANSMIT_STATE;
//        	return 1;
//    	}
//    	else
//    	{
//        	uart_data_error_handler();
//    	}
//#ifdef MQTT_ENABLE
//	}
//#endif
//    return 0;
//}
// void retry_same_command(void)
//{
//	  if (isSubstring(g_arUartRxFinal, (const u8 *)CONNECTION_LOSS, g_stUartInfo.rxIndex, (u8)strlen(CONNECTION_LOSS)) >= 0)
//	  {
//
//#ifdef MQTT_ENABLE
//	    	g_stUartInfo.uart_tx_command_no = get_comand_number((const u8*)MQTT_START);
//#endif
//			gOperState = TRANSMIT_STATE;
//	 }
//
//	 else if(g_stUartInfo.uart_retry_count > 0U)
//	 {
//		 g_stUartInfo.uart_retry_count--;
//		 gOperState = TRANSMIT_STATE;
//	}
//	/* if we achieve retry limit go to tx state and start executing from 1st comand*/
//	else
//	{
//		gOperState = TRANSMIT_STATE;
//	    g_stUartInfo.uart_tx_command_no = 0;
//	}
//}
//
//int isSubstring(const u8 *source, const u8 *substr, u16 source_length, u8 substr_length)
//{
//    u8 match_index = 0;
//    int return_value = -1;
//    for (u16 i = 0; i <= source_length; i++)
//    {
//        if (source[i] == substr[match_index])
//        {
//            match_index++;
//            if (match_index == substr_length)
//            {
//            	return_value = i;
//                break; /* Return non-zero value to indicate match and return index value of ending matching */
//            }
//        }
//        else
//        {
//            match_index = 0;
//        }
//    }
//
//    return return_value; /* Return -1 to indicate no match */
//}
//
//
// void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
//{
//	/* Indicate that huart is intentionally unused */
//	(void)huart;
//
//    /* Check state value and flag */
//    if ((gOperState == WAITING_STATE) && (!g_stUartInfo.tx_complete)) {
//        /* Update next state value */
//        gOperState = RECEIVE_STATE;
//        /* Set flag for satisfy condition in RECEIVE_STATE */
//        g_stUartInfo.tx_complete = true;
//        g_stUartInfo.init_rx = true;
//    }
//}
//
//
//
//void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
//{
//
//	/* Indicate that huart is intentionally unused */
//	(void)huart;
//
//		/* Check state value and flag */
//		if ((g_stUartInfo.tx_complete) && (!g_stUartInfo.init_rx))
//		{
//			g_arUartRxFinal[g_stUartInfo.rxIndex] = rx_one_byte;
//			g_stUartInfo.rxIndex++;
//
//			/* Recall API */
//			(*uart_rx_fp)(&huart2, (u8 *)&rx_one_byte, 1);
//
//		}
//
//}
//
//
//
// void http_get_responce(u8 *response_u8p,u32 length, void* arg)
//{
//	//memcpy(&arg,response_u8p,length);
//	 void http_get_responce(u8 *response_u8p,uint16_t length, void* arg)
//	{
////		 *g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].returnValue_u8p = (response_u8p,leght,userModemConfig.topic_name,strlen(userModemConfig.topic_name))
//		//memcpy(&arg,response_u8p,length);
//
//	}
//}
// void uartrx_data_handler(void)
//{
//	if(g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].importData_vp != NULL)
//	{
//		if(memcmp((const u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p,(const u8*)GSM_SIGNAL_STRENGTH,strlen(GSM_SIGNAL_STRENGTH)) == 0)
//		{
//			for(u8 i =0 ;i <g_stUartInfo.rxIndex ;i++)
//			{
//				if((g_arUartRxFinal[i] >= (u8)'0') && (g_arUartRxFinal[i] <= (u8)'9') && ((u8)strlen(( char *)g_stGsmResp.signal_strength) < 3U))
//				{
//					*(u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].importData_vp = g_arUartRxFinal[i];
//					g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].importData_vp++;
//				}
//			}
//		}
//
//		else if(memcmp((const u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p,(const u8*)GSM_IEMI_NUMBER_CMD,strlen(GSM_IEMI_NUMBER_CMD)) == 0)
//		{
//			for(u8 i =0 ;i <g_stUartInfo.rxIndex ;i++)
//			{
//				if((g_arUartRxFinal[i] >= (u8)'0') && (g_arUartRxFinal[i] <= (u8)'9') && ((u8)strlen(( char *)g_stGsmResp.iemi_number) < 21U))
//				{
//					*(u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].importData_vp = g_arUartRxFinal[i];
//					g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].importData_vp++;
//				}
//			}
//		}
//		else
//		{
//			/* do nothing*/
//		}
//	}
//}
//
// void uart_data_error_handler(void)
//{
//    if ((isSubstring(g_arUartRxFinal, (const u8 *)ERROR_MESSAGE, g_stUartInfo.rxIndex, (u8)strlen(ERROR_MESSAGE)) >= 0) ||
//        (isSubstring(g_arUartRxFinal, (const u8 *)CONNECTION_LOSS, g_stUartInfo.rxIndex, (u8)strlen(CONNECTION_LOSS)) >= 0))
//    {
//    	g_stUartInfo.rx_error_rsp = 1;
//        /* if error occurs at this two commands ignore it and move forward */
//        if ((memcmp((const u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p, (const u8*)OPEN_BEARER_CMD, strlen(OPEN_BEARER_CMD)) == 0) ||
//
//            (memcmp((const u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p, (const u8*)INIT_HTTP_CONNECT, strlen(INIT_HTTP_CONNECT)) == 0)
//#ifdef MQTT_ENABLE
//
//		||	(memcmp((const u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p, (const u8*)MQTT_START, strlen(MQTT_START)) == 0)
//#endif
//
//        || (memcmp((const u8*)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p, (const u8*)FTP_CONNECTION_CLOSE, strlen(FTP_CONNECTION_CLOSE)) == 0))
//        {
//            g_stUartInfo.uart_tx_command_no++;
//            g_stUartInfo.uart_retry_count = 0;
//            gOperState = TRANSMIT_STATE;
//        }
//        else
//        {
//            retry_same_command();
//        }
//
//    }
//}
//
//
//
//
//
// void uart_send_command(void)
//{
//	u16 final_length;
//    (void)memset(g_arUartTx_u8, 0, sizeof(g_arUartTx_u8));
//
//#ifdef MQTT_ENABLE
//	/* new functionality added for MQTT connection*/
//	if((g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p[0] == (const u8)'$') && (g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p[1] == (const u8)'M'))
//	{
//		make_mqtt_cmd(g_arUartTx_u8,&final_length);
//	}
//
//	else
//	{
//#endif
//	    u16 local_comand_length;
//	    u16 local_comand_arg_length;
//
//		/* For connect and publish command number, data length should be determined by the first byte of data in data frame */
//		local_comand_length = (u8)strlen((const char *)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p);
//
//		if (local_comand_length > 0U)
//		{
//			(void)memcpy(g_arUartTx_u8, g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comand_u8p, local_comand_length);
//		}
//
//		local_comand_arg_length = (u8)strlen((const char *)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comandArg_u8p);
//
//		if (local_comand_arg_length > 0U)
//		{
//			u8* temp_addr;
//			//temp_addr = g_arUartTx_u8 + (local_comand_length * sizeof(u8));
//			temp_addr = &g_arUartTx_u8[local_comand_length * sizeof(u8)];
//			(void)memcpy(temp_addr, g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].comandArg_u8p, local_comand_arg_length);
//		}
//
//		g_arUartTx_u8[local_comand_length + local_comand_arg_length] = '\r';
//		g_arUartTx_u8[local_comand_length + local_comand_arg_length + 1U] = '\n';
//		final_length = local_comand_length + local_comand_arg_length + 2U;
//
//		if(g_stUartInfo.uart_tx_command_no == get_comand_number((const u8*)FTP_CLIENT_USER_NAME_CMD) || g_stUartInfo.uart_tx_command_no ==   get_comand_number((const u8*)FTP_CLIENT_PASSWORD_CMD)
//				|| g_stUartInfo.uart_tx_command_no == get_comand_number((const u8*)FTP_PASSIVE_MODE_CMD)  || g_stUartInfo.uart_tx_command_no == get_comand_number((const u8*)FTP_FILE_DOWNLOAD_CMD))
//		{
//			g_arUartTx_u8[final_length] = END_OF_DATA_DECIMAL;
//			final_length++;
//		}
//
//#ifdef MQTT_ENABLE
//	}
//#endif
////////////////////////////////////////   TEMP CODE FOR USING LIBRARY FOR GETTING BUFFER FROM API  /////////////////////////////////////////////////////
//
//	//connack_return_codes a;
//    while ((*uart_tx_fp)(&huart2, g_arUartTx_u8, final_length) != HAL_OK)
//    {
//        /* Retry until successful */
//    }
//}
//
//
//
// void set_uart_tx_condition(void)
//{
//	//g_stUartInfo.previous_comand_no = 0;
//
//	/* Set UART retry count by checking curent comand_no_value*/
//	if (g_stUartInfo.uart_tx_command_no == 0)
//	{
//		g_stUartInfo.uart_retry_count =
//		g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].retryCount_u8;
//	}
//	else if (g_stUartInfo.uart_tx_command_no != 0)
//	{
//		if(g_stUartInfo.uart_tx_command_no != g_stUartInfo.previous_comand_no)
//		{
//			g_stUartInfo.uart_retry_count =	g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].retryCount_u8;
//		}
//	}
//
//    g_stUartInfo.tx_complete = false;
//
//  //  if(g_stUartInfo.uart_tx_command_no > 0)
//    	//memcpy(&temp_2D_array[g_stUartInfo.uart_tx_command_no-1][0],&g_arUartRxFinal[0], 99);
//    /* Clear the UART Rx buffer */
//    (void)memset(g_arUartRxFinal, 0xFF, sizeof(g_arUartRxFinal));
//
//    /* Set response length */
//    g_stUartInfo.responce_length = strlen((const char *)g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].returnValue_u8p);
//
//    /* Set timer overflow value */
//    g_stTimerParam.dest_timerovrflow_value = g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].timeout_u32;
//
//    /* Set UART retry count */
//    g_stUartInfo.previous_comand_no = g_stUartInfo.uart_tx_command_no;
//    g_stUartInfo.rx_error_rsp = 0;
//    g_stUartInfo.rxIndex = 0;
//
//}
//
//
//
// u8 *strrfind(const u8 *string, const u8 *find, uint8_t len, size_t find_len) {
//     const u8 *cp;
//
//     // Ensure the substring length is not greater than the length to be searched
//     if (find_len > len) {
//         return NULL;
//     }
//
//     // Start searching from the end of the specified length
//     for (cp = string + len - find_len; cp >= string; cp--) {
//         if (strncmp((const char *)cp,(const char *) find, find_len) == 0) {
//        	 /*inc by 4 because  :- (3) for topic length and 1 for null*/
//        	 cp = cp + (find_len+ 1);
//             return (u8 *)cp;
//         }
//     }
//     return NULL;
// }
//
//void uart_state_machine(void)
//{
//    switch (gOperState)
//    {
//        case RECEIVE_STATE:
//        {
//            if ((g_stUartInfo.rxIndex == 0U) && (g_stUartInfo.tx_complete) && (g_stUartInfo.init_rx))
//            {
//                g_stUartInfo.init_rx = false;
//                gOperState = WAITING_STATE;
//
//                (*uart_rx_fp)(&huart2, &rx_one_byte, 1U);
//            }
//
//            break;
//        }
//
//        case TRANSMIT_STATE:
//        {
//            if (g_stUartInfo.uart_tx_command_no < (sizeof(g_stMainUartCmdTX) / sizeof(g_stMainUartCmdTX[0])))
//            {
//                set_uart_tx_condition();
//                uart_send_command();
//                gOperState = WAITING_STATE;
//            }
//            break;
//        }
//
//        case WAITING_STATE:
//        {
//            /* do nothing */
//            break;
//        }
//
//        case UARTRX_DATA_CHECK:
//        {
//            if ((g_stUartInfo.rxIndex != 0U) && (!g_stUartInfo.init_rx))
//            {
//
//
//#ifdef MQTT_ENABLE
//            	/**/
//            	if(g_stMqttParam.generate_ping_req_flg)
//            	{
//            		check_mqtt_ping_rsp();
//            		if(gOperState != TRANSMIT_STATE)
//            		    gOperState = WAITING_STATE;
//
//            	}
//            	else
//            	{
//#endif
//
//            		if (g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].commandType_u8 == RESPONCE_MATCH)
//            		{
//
//            				check_uart_recieved_data();
//#ifdef MQTT_ENABLE
//            			subscribe_data_handler();
//#endif
//
//            			/*check state is not changed*/
//            			if(gOperState != TRANSMIT_STATE)
//            				gOperState = WAITING_STATE;
//
//            			g_stTimerParam.one_byte_rx_cntr = CLEAR_VALUE;
//            		}
//            		else if ((g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].commandType_u8 == DELAY_AND_CALL_BACK_TYPE) && (g_stTimerParam.delay_timout))
//            		{
//            			/* this condition for gsmp responce value store purpose*/
//
//            			if (g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].response_callback != NULL)
//            			{
//            				 g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].response_callback(g_arUartRxFinal, g_stUartInfo.rxIndex, 0U);
//
//            			}
//            			g_stTimerParam.delay_timout = false;
//            			g_stUartInfo.rxIndex = 0;
//            			g_stUartInfo.uart_tx_command_no++;
//            			g_stUartInfo.uart_retry_count = 0;
//            			gOperState = TRANSMIT_STATE;
//
//                }
//
////                 //REMOVE this part of code because working on mqtt
//                else if (  g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].commandType_u8 == DELAY_TYPE   && (g_stTimerParam.delay_timout))
//                {
////                    check_uart_recieved_data();
////
////
////                    if (gOperState == TRANSMIT_STATE)
////                    {
////                        g_stTimerParam.time_out_counter = 0U;
////                        g_stTimerParam.dest_timerovrflow_value = 0U;
////                    }
////                    if (g_stTimerParam.tx_timout && (gOperState != TRANSMIT_STATE))
////                    {
////                        retry_same_command();
////                        g_stTimerParam.tx_timout = false;
//                	g_stTimerParam.delay_timout = false;
//                	g_stUartInfo.rxIndex = 0;
//                	g_stUartInfo.uart_tx_command_no++;
//                	g_stUartInfo.uart_retry_count = 0;
//                	gOperState = TRANSMIT_STATE;
////                    }
//                }
//                else
//                {
//                	/* do nothing*/
//                }
//#ifdef MQTT_ENABLE
//            }
//#endif
//            }
//            break;
//        }
//
//        default:
//        {
//            /* do nothing */
//            break;
//        }
//    }
//}
//
//
//void timer6_overflow()
//{
//	g_stTimerParam.timer_inrtpt_flg = 1;
//	//(void)htim;
//
//}
//
//void publish_message_afer_time()
//{
//	/*check some condition for proper time value check*/
//	if( !g_stMqttParam.send_msg_flg && !g_stMqttParam.generate_ping_req_flg && g_stMqttParam.mesg_tx_speed > 0)
//	{
//		/* semd matt_comand_no i*/
//		g_stUartInfo.uart_tx_command_no = get_comand_number((const u8*)MQTT_PING) + 1;
//		gOperState = TRANSMIT_STATE;
//		g_stMqttParam.send_msg_flg = 1;
//
//	}
//}
//void timer_intrupt_handler()
//{
//	if(g_stTimerParam.timer_inrtpt_flg)
//	{
//		/* Start counting when we complete tx and start receiving */
//		/* Counter value will update from this callback only */
//		if ((g_stUartInfo.tx_complete) && (!g_stUartInfo.init_rx) && (gOperState == WAITING_STATE) &&  (g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].commandType_u8 == RESPONCE_MATCH))
//		{
//			if ((g_stTimerParam.one_byte_rx_cntr >= COUNT_MS))
//			{
//				gOperState = UARTRX_DATA_CHECK;
//			}
//			else
//			{
//				g_stTimerParam.one_byte_rx_cntr++;
//			}
//		}
//
//
//		//if(delay_timout)
//    	if((g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].commandType_u8 == DELAY_AND_CALL_BACK_TYPE) && (!g_stTimerParam.delay_timout) && (gOperState == WAITING_STATE))
//		{
//			if(g_stTimerParam.delay_timeout_counter >= g_stMainUartCmdTX[g_stUartInfo.uart_tx_command_no].timeout_u32)
//			{
//				g_stTimerParam.delay_timout = true;
//				gOperState = UARTRX_DATA_CHECK;
//
//			}
//			else
//			{
//				g_stTimerParam.delay_timeout_counter++;
//			}
//		}
//    /* ping counting */
//    // static int check = 0;
//    /* check timer overflow condition*/
//    /* 19000 is set to test code at low time value*/
//#ifdef MQTT_ENABLE
//		if( g_stUartInfo.uart_tx_command_no > get_comand_number((const u8*)MQTT_START)
//		{
//			if(((g_stMqttParam.ping_counter >= 40000 && !g_stMqttParam.generate_ping_req_flg)
//						|| (g_stMqttParam.ping_counter >= 40000 / 2
//							&& g_stMqttParam.generate_ping_req_flg)))
//			{
//					RESET_PING_COUNTER;
//					gOperState = TRANSMIT_STATE;
//
//					if(!g_stMqttParam.generate_ping_req_flg)
//					{
//							g_stMqttParam.generate_ping_req_flg = true;
//							/*change state value to send mqtt ping*/
//							g_stUartInfo.uart_tx_command_no =  get_comand_number((const u8*)MQTT_PING) - 1;
//
//
//					}
//					else if(g_stMqttParam.generate_ping_req_flg)
//					{
//						g_stMqttParam.generate_ping_req_flg = false;
//						g_stMqttParam.mesg_tx_speed = 0;
//						g_stMqttParam.send_msg_flg = 0;
//						g_stMqttParam.speed_counter = 0;
//						/*change state value to make mqtt connection again*/
//						g_stUartInfo.uart_tx_command_no = get_comand_number((const u8*)MQTT_START);
//					}
//			}
//			else
//			{
//				g_stMqttParam.ping_counter++;
//			}
//		}
//		else
//		{
//			g_stMqttParam.ping_counter = 0;
//		}
//
//
//
//		/* this part of code for counting seconde value is data recieved from mqtt server*/
//		if(g_stMqttParam.send_msg_flg)
//		{
//			g_stMqttParam.speed_counter++;
//			if(g_stMqttParam.speed_counter >= g_stMqttParam.mesg_tx_speed*60*1000)
//			{
//				g_stMqttParam.speed_counter = 0;
//				g_stMqttParam.send_msg_flg = 0;
//			}
//		}
//#endif
//
//
//		g_stTimerParam.timer_inrtpt_flg = 0;
//	}
//}
//
//
//void check_mqtt_ping_rsp()
//{
//		//g_stTimerParam.response_check = false;
//		if((check_uart_recieved_data() == 1) && (!g_stUartInfo.rx_error_rsp))
//		{
//			g_stMqttParam.generate_ping_req_flg = false;
//			g_stMqttParam.ping_counter = 0;
//
//		}
//		if(g_stUartInfo.rx_error_rsp)
//		{
//			g_stMqttParam.generate_ping_req_flg = false;
//			g_stMqttParam.ping_counter = 0;
//			g_stUartInfo.uart_tx_command_no = get_comand_number((const u8*)MQTT_START);
//			gOperState = TRANSMIT_STATE;
//		}
//}
//void subscribe_data_handler()
//{
//	u8 *temp;
//	//g_stGsmResp.mqtt_subscribe_rsp[0]
//	/* strrfind  function gives me adress of orginal data from long buffer of mqtt_subscribe responce*/
//
//	temp = strrfind((const u8*)g_arUartRxFinal, (const u8*)userModemConfig.topic_name, g_stUartInfo.rxIndex, strlen((const char*)userModemConfig.topic_name));
//	if(temp != NULL)
//	{
//		g_stGsmResp.mqtt_subscribe_rsp[0] = *temp;
//		g_stGsmResp.mqtt_subscribe_rsp[1] = *(temp+1);
//
//		if(g_stGsmResp.mqtt_subscribe_rsp[0] >= 48 && g_stGsmResp.mqtt_subscribe_rsp[0] <= 57)
//		{
//			g_stMqttParam.mesg_tx_speed = atoi((const char*)temp);
//		}
//	}
//}
//
//
//
//u8 get_comand_number(const u8  *start)
//{
//
//	for(u8 temp_cmd_no = 0; temp_cmd_no < (sizeof(g_stMainUartCmdTX) / sizeof(g_stMainUartCmdTX[0])); temp_cmd_no++)
//	{
//		if(memcmp((const u8*)g_stMainUartCmdTX[temp_cmd_no].comand_u8p, (const u8*)start, strlen((const char*)start)) == 0)
//		{
//			return temp_cmd_no;
//		}
//	}
//	return 0;
//}
//
//static void ftp_make_ip_and_port_passive_mode(u8 *response_u8p, u16 length, void* arg)
//{
//	for(int index = 0; index < length; index++)
//	{
//		/* detect start of IP adress and port number data*/
//		if(response_u8p[index] == '(')
//		{
//			ftp_extract_ip_and_port(&response_u8p[index],FTP_DATA_CONNECTION_CMD);
//			return;
//		}
//	}
//}
//
//
//
//
//void int_to_str(u16 number, u8 *result, u8 base) {
//
//    // Ensure the number is non-negative
//    if (number < 0) {
//        number = 0;  // Handle this edge case
//    }
//
//
//    // Convert number to string
//    u8 *current_position = result;
//    u8 *start_position = result;
//
//    // Convert number to string
//    for (; number > 0; number /= base) {
//        int digit = number % base;
//        *current_position++ = (digit < 10) ? (digit + '0') : (digit - 10 + 'a');
//    }
//
//    // Null-terminate the string
//    *current_position = '\0';
//
//    // Reverse the string
//    u8 *end_position = current_position - 1;
//    for (; start_position < end_position; start_position++, end_position--) {
//        uint8_t temp = *start_position;
//        *start_position = *end_position;
//        *end_position = temp;
//    }
//
//    // Handle the case when number is 0
//    if (result == current_position) {
//        *current_position++ = '0';
//        *current_position = '\0';
//    }
//}
//
//
//
//
//void ftp_extract_ip_and_port(const u8 *input, u8 *output_str) {
//    s32 p1, p2, p3, p4, p5, p6;
//    u8 ip_address[16] = {0}; // Buffer for IP address
//    u8 port_str[6] = {0}; // Buffer for port number
//    const u8 temp_start_tcp[] = "AT+CIPSTART=TCP,";
//
//    // Initialize output string with default error message
//    memcpy(output_str, "Error: Could not parse input string.", 36);
//    output_str[36] = '\0'; // Ensure null-termination
//
//    // Parse the input string for 6 integers
//    if (sscanf((const char *)input, "(%d,%d,%d,%d,%d,%d)", &p1, &p2, &p3, &p4, &p5, &p6) == 6) {
//        /* Manually construct the IP address */
//    	int_to_str(p1, ip_address, 10);  // Convert first part of IP to string
//    	u8 *ip_ptr = ip_address + strlen((char *)ip_address);
//        *ip_ptr++ = '.';  // Add dot separator
//
//        int_to_str(p2, ip_ptr, 10);  // Append second part
//        ip_ptr += strlen((char *)ip_ptr);
//        *ip_ptr++ = '.';
//
//        int_to_str(p3, ip_ptr, 10);  // Append third part
//        ip_ptr += strlen((char *)ip_ptr);
//        *ip_ptr++ = '.';
//
//        int_to_str(p4, ip_ptr, 10);
//        ip_ptr += strlen((char *)ip_ptr);
//        // Append fourth part
//        *ip_ptr = '\0';  // Null-terminate the IP address string
//
//        // Calculate port number from p5 and p6
//        u16 port = (p5 * 256) + p6;
//        int_to_str(port, port_str, 10);  // Convert port to string
//
//        // Construct the final output string
//        memcpy(output_str, temp_start_tcp, strlen((const char *)temp_start_tcp)); // Copy command prefix
//        memcpy(output_str + strlen((const char *)temp_start_tcp), ip_address, strlen((const char *)ip_address));  // Add IP address
//        memcpy(output_str + strlen((const char *)temp_start_tcp) + strlen((const char *)ip_address), ",", 1);  // Add comma separator
//        memcpy(output_str + strlen((const char *)temp_start_tcp) + strlen((const char *)ip_address) + 1, port_str, strlen((const char *)port_str));  // Add port number
//        output_str[strlen((const char *)temp_start_tcp) + strlen((const char *)ip_address) + 1 + strlen((const char *)port_str)] = '\0'; // Null-terminate
//    }
//}
//static void ftp_copy_data_flash(u8 *response_u8p, u32 length, void* arg)
//{
//
//
//	 FLASH_EraseInitTypeDef EraseInitStruct;
//	 uint32_t SectorError = 0;
//	 EraseInitStruct.TypeErase = FLASH_TYPEERASE_SECTORS;
//	 EraseInitStruct.Sector =  GetSector(FTP_RESP_STORE_LOCAION);  // Implement GetSector to return the correct sector number
//	 EraseInitStruct.NbSectors = 1;
//	 EraseInitStruct.VoltageRange = 0x00000002U;
//	 EraseInitStruct.Banks = 1U;
//
//	HAL_StatusTypeDef status = HAL_FLASHEx_Erase(&EraseInitStruct, &SectorError);
//	g_stFlashInfo.opr_state = 0;
//	g_stFlashInfo.flash_addr = FTP_RESP_STORE_LOCAION;
//
//	u8 addr_offset = (u8)isSubstring(response_u8p, (const u8 *)CONNECT_OK, g_stUartInfo.rxIndex, (u8)strlen(CONNECT_OK));
//	/* 2(for \r and \n ) + 1 for next adress original starting adress of server responced file*/
//	addr_offset += 3;
//	/*actuall length of responce is total_respone - offset("length from 0 to CONNECT_OK_RSP") and - 11("\r\nCLOSED\r\n" rsp) */
//	write_1024bytes_to_flash(&response_u8p[addr_offset], length-addr_offset-11, g_stFlashInfo.flash_addr);
//}
//
//void write_1024bytes_to_flash(uint8_t *srcAddress, uint32_t length, uint32_t dstAddress)
//{
//
//
//
//    uint32_t size = length;
//    uint32_t data;
//
//    HAL_FLASH_Unlock();
//
//
//    for (uint32_t i = 0; i < size; i += 4)
//    {
//         data = *(__IO uint32_t *)(srcAddress + i);
//         HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, dstAddress + i, data);
//    }
//
//    HAL_FLASH_Lock();
//
//}
//
////void temp_flash_data()
////{
//////	while(g_stUartInfo.uart_tx_command_no == 17 && globle_index > 0)
//////	{
////	if(g_stUartInfo.rxIndex == 2048)
////	{
////		switch(g_stFlashInfo.opr_state)
////		{
//////			case 0:
//////			{
//////
//////			}
////			case 0 :
////			{
////				write_1024bytes_to_flash(g_arUartRxFinal,1024,g_stFlashInfo.flash_addr);
////				g_stFlashInfo.flash_addr += 1024;
////				//memset(g_arUartRxFinal,0,1024);
////				g_arUartRxFinal[0] = rx_one_byte;
////				g_stUartInfo.rxIndex = 1;
////				g_stFlashInfo.chunk_number++;
////				//g_stUartInfo.rxIndex = 0;
////				globle_index++;
////				(*uart_rx_fp)(&huart2, (u8 *)&rx_one_byte, 1);
////
////				break;
////			}
////		}
////
//////		if(g_stFlashInfo.flash_addr == 0x08040000)
//////		{
//////			g_stFlashInfo.opr_state = 0;
//////		}
//////		else if((g_stFlashInfo.flash_addr > 0x08040000) && (g_stFlashInfo.flash_addr < 0x08040000 + 1024*16))
//////		{
//////			g_stFlashInfo.opr_state = 1;
//////		}
//////		else if(g_stFlashInfo.flash_addr ==  0x08040000 + 1024*16)
//////		{
//////			g_stFlashInfo.opr_state =  0;
//////		}
////	}
//////	}
////}
//
////void clear_memrey_data()
////{
////	static check_clear = 0;
////	if(!check_clear)
////	{
////	 FLASH_EraseInitTypeDef EraseInitStruct;
////	 uint32_t SectorError = 0;
////	 EraseInitStruct.TypeErase = FLASH_TYPEERASE_SECTORS;
////	 EraseInitStruct.Sector = 5;  // Implement GetSector to return the correct sector number
////	 EraseInitStruct.NbSectors = 1;
////	 EraseInitStruct.VoltageRange = 0x00000002U;
////	 EraseInitStruct.Banks = 1U;
////	//    memcpy(( uint32_t*)data_before_flash,( uint32_t*)APP_1_IMG_CONTENT_ADDR,16);
////	HAL_StatusTypeDef status = HAL_FLASHEx_Erase(&EraseInitStruct, &SectorError);
////	g_stFlashInfo.opr_state = 0;
////	g_stFlashInfo.flash_addr = 0x08020000;
////	check_clear = 1;
////	}
////}
//
///**
//// _stFlash = 0x08000000;
////
////_lnBootloader = 0x10000;    /* 64 KB for the bootloader */
////_lnScratch = 0x20000;       /* 128 KB for the scratch section */
////_lnImg = 0x80000           /* 112 KB for each image */
////_lnImgHeader = 0x200;       /* 512 bytes for the header */
////
/////* Size of the (consecutive) flash memory */
////_lnFlash = (1024K);
////
////__stFlash = 0x08000000;           /* Start address of flash memory */
////_stImgHeader = _stFlash + _lnBootloader;       /* Start address of the first image header */
////_stImgContent = _stImgHeader + _lnImgHeader;  /* Start address of the first image content */
////_stImg2Header = _stImgHeader + _lnImg;        /* Start address of the second image header */
////_stImg2Content = _stImg2Header + _lnImgHeader; /* Start address of the second image content */
////
////_lnImgContent = _lnImg - _lnImgHeader;        /* Size of the image content */
////_lnUsrFlash = 1024K - 2 * _lnImg - _lnBootloader - _lnScratch; /* Size of user flash area */
////_stUsrFlash = _stImg2Content + _lnImgContent; /* Start address of the user flash area */
////_stScratch = _stUsrFlash + _lnUsrFlash;       /* Start address of the scratch area */
////**/
//
//
