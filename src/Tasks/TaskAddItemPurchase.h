#ifndef SRC_TASKS_TASKADDITEMPURCHASE_H_
#define SRC_TASKS_TASKADDITEMPURCHASE_H_
// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
#include <vector>
// project headers -------------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings ---------------------------------------------------------------------
#include <bits/stringfwd.h>
class TransactionData;
using core::Context;

/**
 *  @brief Class task for add item purchase
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  04-07-2017
 */
class TaskAddItemPurchase : public core::Task{
public:
	TaskAddItemPurchase();
	virtual ~TaskAddItemPurchase();
	/**
	 *
	 * @param context - Current workout context
	 * @return result
	 */
	TASK_RESULT execute(core::Context *context);

private:
	/**
	 *
	 * @brief Parser Request Data Purchase Item From Command (ITE) To Params
	 * @param data - Data Item To Parser
	 * @param count - Count Item Value
	 * @param name - Item Name
	 * @param price - Item Price
	 * @param action - Action Add or Remove Item From Purchase Item List
	 * @param total  - Current Total Amount
	 * @return status - Status Parser
	 */
	bool parserItemData(std::string data, std::string &id, std::string& name, std::string &descripcion, char &signo, long double& price, long double& total);
};

#endif /* SRC_TASKS_TASKADDITEMPURCHASE_H_ */
