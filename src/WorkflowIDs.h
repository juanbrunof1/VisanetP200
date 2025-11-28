#ifndef SRC_WORKFLOWIDS_H_INCLUDED
#define SRC_WORKFLOWIDS_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

struct WorkFlowIDs {
	enum type {
		HOME							=  	0,
		BOOT							=	1,
		ECR_CONFIG       	  			=	2,
		ECR_CARD_REQUEST	  			=	3,
		ECR_ONLINE_TRANSACTION_STATUS	=	4,
		ECR_CARD_REMOVE					=	5,
		ECR_PURCHASE_ITEM				=	6,
		INJECT_MASTER_KEY				=	7,
		ECR_SIGNATURE					=	8,
		ECR_EDIT_CONFIG					=	9,
		ECR_DSP							=	10,
		ECR_READ_RAW_MSR				=	11,
		ECR_EDIT_BINES					=	12,
		TEST							=  255
	};
};

#endif
