#ifndef SRC_TASKS_ENCDATA_H_INCLUDED
#define SRC_TASKS_ENCDATA_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskEncData : public core::Task {
public:
	TaskEncData() : core::Task("EncryptData") {};
	~TaskEncData();
	TASK_RESULT execute(core::Context *context);

//	int convDsp2Hex(const char *dsp, size_t dsp_len, char *hex, const size_t max_hex_len);
//	bool hex2binCh(char in, uint8_t * out);

};
#endif
