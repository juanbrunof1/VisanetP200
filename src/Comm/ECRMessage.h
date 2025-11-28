/*
 * ECRMessage.h
 *
 *  Created on: 6/6/2017
 *      Author: ArielG3
 */

#ifndef SRC_COMM_ECRMESSAGE_H_
#define SRC_COMM_ECRMESSAGE_H_

#include "ECR.h"
#include "../TransactionData.h"

class Request;
class Response;

/**
 * @class ECRMessage
 *
 * @brief  Clase que representa un mensage ECR, contiene la logica de interpretar
 * los peticiones y armar las respuestas, asi como chequear el formato del Mensage.
 *
 * @see Request
 * @see Response
 *
 *
 * @author ArielG3.
 * @date 2/6/2017
 */

class ECRMessage {
public:

	/*
	 * @brief Constructor de la clase.
	 */
	ECRMessage(TransactionData* td);

	/*
	 * @brief Destructor virtual
	 */
	virtual ~ECRMessage();

	/*
	 * @brief Este metodo se encarga de interpretar la trama recibida
	 * desde el agente y escribirla el Transaction Data.
	 *
	 * @see TransactionData
	 */
	int receiveRequest(unsigned char* readBuffer);

	/*
	 * @brief Este metodo se encarga de conformar la trama con los datos
	 * almacenados en el Transaction Data para para enviar.
	 *
	 * @see TransactionData
	 */
	unsigned char* sendResponse(TransactionData* td);

	/*
	 * @brief Este metodo se encarga de chequear el formato de la trama,
	 * asi como el LRC y el tamaño.
	 */
	ECRCode checkPackage(unsigned char *buf, unsigned int bufLen);
	//ECRCode checkPackage3(unsigned char *buf, unsigned int bufLen, unsigned char startChar, unsigned char stopChar);

	unsigned long exceptionMessages();

protected:

	/*
	 * @brief Este metodo se encarga de chequear el LRC de la trama.
	 */
	virtual int checkLRC(unsigned char * pucBuf, unsigned int uiLen);

	/*
	 * @brief Este metodo se encarga de chequear el formato de los campos
	 * de la trama así como el tamaño.
	 */
	virtual int checkMsg(unsigned char *recvbuf);

	/*
	 * @brief Este metodo se encarga de calcular el LRC de la trama.
	 */
	virtual unsigned char ucCalcLRC(unsigned char *pucBuf,  unsigned int uiPktSize);

private:
	Request* request;
	Response* response;

	TransactionData* td;
	unsigned char SENDBUF[2500];	//TODO: JPP, Asegurarse que el tamaño "máximo" de la firma quepa en este buffer!

};

#endif /* SRC_COMM_ECRMESSAGE_H_ */
