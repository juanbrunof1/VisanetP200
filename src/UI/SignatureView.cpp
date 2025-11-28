// related header --------------------------------------------------------------------------------------
#include "SignatureView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <cstdio>
#include <fstream>
#include <iostream>
#include <cstring>
#include <cstddef>
#include <streambuf>
#include <pthread.h>
#include <stdlib.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include "html/jsobject.h"
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

#include <sys/types.h>
#include <sys/timeb.h>
#include <libpng12/png.h>
#include <stdlib.h>
#include <stdio.h>
#include "../Utils/Base64.h"
#include "../Utils/Zip.h"
#include "../Utils/Converter.h"
using namespace core;
using namespace vfigui;
using namespace std;
#if defined(_MX925) || defined(_P400)
	#include "../GD/gdpp.h"
	using namespace GD;
#endif

SignatureView::SignatureView() {
	this->setHtmlTemplate("Signature.html");
}

void SignatureView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void SignatureView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}



void SignatureView::prepareContent() {
	char tmp[5];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::OK);
	values["ret_code_enter"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

	sprintf(tmp, "%d", (int)SignatureView::BACK);
	values["ret_code_clean"]=tmp;

}

#if defined(_MX925) || defined(_P400)
std::string showScaleResult(string filename, string filename_scale, gdInterpolationMethod interpolation){

	std::string data_filename;
	std::string data_filename_scale;
	std::ifstream in_filename(filename.c_str(), std::ios::in | std::ios::binary);
	if (in_filename.good())
	{
		// ESCALAR LA IMAGEN ORIGINAL
		Image im_filename(in_filename, GD::Png_tag());
		if (im_filename.good())
		{
			Size size;
			im_filename.GetSize(size);
			in_filename.seekg(0, std::ios::end);
			data_filename.resize(in_filename.tellg());
			in_filename.seekg(0, std::ios::beg);
			in_filename.read(&data_filename[0], data_filename.size());
			in_filename.close();
			LOGF_TRACE("ANTES >>>>>>>>>>> Width = %d Height = %d", size.W(), size.H());
			LOGF_TRACE("Data Size = %d ", data_filename.size());

			im_filename.SetInterpolationMethod(interpolation);
			std::ofstream out(filename_scale.c_str(), std::ios_base::out | std::ios_base::binary );
			GD::Image* im_scale = im_filename.Scale(size.W()/4,size.H()/4);
			im_scale->Png(out);
			out.close();
			delete im_scale;
		}

		// LEER LA DATA DE LA IMAGEN ESCALADA
		std::ifstream in_filename_scale(filename_scale.c_str(), std::ios::in | std::ios::binary);
		if (in_filename_scale.good())
		{
			Image im_filename_scale(in_filename_scale, GD::Png_tag());
			if (im_filename_scale.good())
			{
				Size size;
				im_filename_scale.GetSize(size);
				in_filename_scale.seekg(0, std::ios::end);
				data_filename_scale.resize(in_filename_scale.tellg());
				in_filename_scale.seekg(0, std::ios::beg);
				in_filename_scale.read(&data_filename_scale[0], data_filename_scale.size());
				in_filename_scale.close();
				LOGF_TRACE("DESPUES >>>>>>>>>>> Width = %d Height = %d", size.W(), size.H());
				LOGF_TRACE("Data Size = %d ", data_filename_scale.size());
			}
		}
	}

		LOGF_TRACE("DATA READ COMPRESS SIGNATURE FILE \n");
		std::string data_filename_scale_hex = Converter::AsciiToHex(data_filename_scale);
		for(unsigned int i = 0 ; i < data_filename_scale_hex.size(); i+=140){
				LOGF_TRACE("%s",data_filename_scale_hex.substr(i, 140).c_str());
		}

	return data_filename_scale;
}
#endif

SignatureView::VIEW_RESULT SignatureView::show() {

	this->prepareContent();
	const char *sightml="";
	std::string data = "";
	int result = uiInvokeURL(this->values,this->htmlTemplate);

	// BUTTON OK PRESS
	if(result == BaseView::OK){
		JSObject v;
		v.load(values["signature"]);
			if(v.isArray()) {
				for(unsigned i=0;i<v.size();i++) {
				printf("%d %d\n",int(v[i]("x")),int(v[i]("y")));
				LOGF_INFO("********** P6 *************");
					}
			}
			else{
				#if defined(_MX925) || defined(_P400)
					string filename = this->values["signature"];
					if(!filename.empty()) {

						string filename_scale = filename;
							   filename_scale = filename_scale.replace(filename_scale.end() - 4 , filename_scale.end() ,"_scale.png");

						// SCALE SIGNATURE IMAGE TO 25%
						data = showScaleResult(filename, filename_scale, GD_BOX);

						// OPTIMIZATION FOR LARGES IMAGES
						if(data.size() > 2048){
							data = showScaleResult(filename, filename_scale, GD_NEAREST_NEIGHBOUR);
						}
						// DELETE IMAGE FILE
						if((std::ifstream(filename.c_str())).good()) remove(filename.c_str());
						if((std::ifstream(filename_scale.c_str())).good()) remove(filename_scale.c_str());
					}
				#endif
			}
	}
    // SAVING IMAGE DATA IN BINARY FORMAT
	values["signatureFile"] = data;

	return (SignatureView::VIEW_RESULT)result;
}


