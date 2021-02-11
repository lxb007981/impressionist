//
// impressionistUI.h
//
// The user interface part for the program.
//


#include <FL/fl_ask.h>

#include <math.h>

#include "impressionistUI.h"
#include "impressionistDoc.h"
#include <string>
#include <sstream>

/*
//------------------------------ Widget Examples -------------------------------------------------
Here is some example code for all of the widgets that you may need to add to the 
project.  You can copy and paste these into your code and then change them to 
make them look how you want.  Descriptions for all of the widgets here can be found 
in links on the fltk help session page.

//---------Window/Dialog and Menubar-----------------------------------
	
	//----To install a window--------------------------
	Fl_Window* myWindow = new Fl_Window(600, 300, "MyWindow");
		myWindow->user_data((void*)(this));	// record self to be used by static callback functions
		
		// install menu bar
		myMenubar = new Fl_Menu_Bar(0, 0, 600, 25);
		Fl_Menu_Item ImpressionistUI::myMenuItems[] = {
			{ "&File",		0, 0, 0, FL_SUBMENU },
				{ "&Load...",	FL_ALT + 'l', (Fl_Callback *)ImpressionistUI::cb_load },
				{ "&Save...",	FL_ALT + 's', (Fl_Callback *)ImpressionistUI::cb_save }.
				{ "&Quit",			FL_ALT + 'q', (Fl_Callback *)ImpressionistUI::cb_exit },
				{ 0 },
			{ "&Edit",		0, 0, 0, FL_SUBMENU },
				{ "&Copy",FL_ALT + 'c', (Fl_Callback *)ImpressionistUI::cb_copy, (void *)COPY },
				{ "&Cut",	FL_ALT + 'x', (Fl_Callback *)ImpressionistUI::cb_cut, (void *)CUT },
				{ "&Paste",	FL_ALT + 'v', (Fl_Callback *)ImpressionistUI::cb_paste, (void *)PASTE },
				{ 0 },
			{ "&Help",		0, 0, 0, FL_SUBMENU },
				{ "&About",	FL_ALT + 'a', (Fl_Callback *)ImpressionistUI::cb_about },
				{ 0 },
			{ 0 }
		};
		myMenubar->menu(myMenuItems);
    m_mainWindow->end();

	//----The window callback--------------------------
	// One of the callbacks
	void ImpressionistUI::cb_load(Fl_Menu_* o, void* v) 
	{	
		ImpressionistDoc *pDoc=whoami(o)->getDocument();

		char* newfile = fl_file_chooser("Open File?", "*.bmp", pDoc->getImageName() );
		if (newfile != NULL) {
			pDoc->loadImage(newfile);
		}
	}


//------------Slider---------------------------------------

	//----To install a slider--------------------------
	Fl_Value_Slider * mySlider = new Fl_Value_Slider(10, 80, 300, 20, "My Value");
	mySlider->user_data((void*)(this));	// record self to be used by static callback functions
	mySlider->type(FL_HOR_NICE_SLIDER);
    mySlider->labelfont(FL_COURIER);
    mySlider->labelsize(12);
	mySlider->minimum(1);
	mySlider->maximum(40);
	mySlider->step(1);
	mySlider->value(m_nMyValue);
	mySlider->align(FL_ALIGN_RIGHT);
	mySlider->callback(cb_MyValueSlides);

	//----The slider callback--------------------------
	void ImpressionistUI::cb_MyValueSlides(Fl_Widget* o, void* v)
	{
		((ImpressionistUI*)(o->user_data()))->m_nMyValue=int( ((Fl_Slider *)o)->value() ) ;
	}
	

//------------Choice---------------------------------------
	
	//----To install a choice--------------------------
	Fl_Choice * myChoice = new Fl_Choice(50,10,150,25,"&myChoiceLabel");
	myChoice->user_data((void*)(this));	 // record self to be used by static callback functions
	Fl_Menu_Item ImpressionistUI::myChoiceMenu[3+1] = {
	  {"one",FL_ALT+'p', (Fl_Callback *)ImpressionistUI::cb_myChoice, (void *)ONE},
	  {"two",FL_ALT+'l', (Fl_Callback *)ImpressionistUI::cb_myChoice, (void *)TWO},
	  {"three",FL_ALT+'c', (Fl_Callback *)ImpressionistUI::cb_myChoice, (void *)THREE},
	  {0}
	};
	myChoice->menu(myChoiceMenu);
	myChoice->callback(cb_myChoice);
	
	//-----The choice callback-------------------------
	void ImpressionistUI::cb_myChoice(Fl_Widget* o, void* v)
	{
		ImpressionistUI* pUI=((ImpressionistUI *)(o->user_data()));
		ImpressionistDoc* pDoc=pUI->getDocument();

		int type=(int)v;

		pDoc->setMyType(type);
	}


//------------Button---------------------------------------

	//---To install a button---------------------------
	Fl_Button* myButton = new Fl_Button(330,220,50,20,"&myButtonLabel");
	myButton->user_data((void*)(this));   // record self to be used by static callback functions
	myButton->callback(cb_myButton);

	//---The button callback---------------------------
	void ImpressionistUI::cb_myButton(Fl_Widget* o, void* v)
	{
		ImpressionistUI* pUI=((ImpressionistUI*)(o->user_data()));
		ImpressionistDoc* pDoc = pUI->getDocument();
		pDoc->startPainting();
	}


//---------Light Button------------------------------------
	
	//---To install a light button---------------------
	Fl_Light_Button* myLightButton = new Fl_Light_Button(240,10,150,25,"&myLightButtonLabel");
	myLightButton->user_data((void*)(this));   // record self to be used by static callback functions
	myLightButton->callback(cb_myLightButton);

	//---The light button callback---------------------
	void ImpressionistUI::cb_myLightButton(Fl_Widget* o, void* v)
	{
		ImpressionistUI *pUI=((ImpressionistUI*)(o->user_data()));

		if (pUI->myBool==TRUE) pUI->myBool=FALSE;
		else pUI->myBool=TRUE;
	}

//----------Int Input--------------------------------------

    //---To install an int input-----------------------
	Fl_Int_Input* myInput = new Fl_Int_Input(200, 50, 5, 5, "&My Input");
	myInput->user_data((void*)(this));   // record self to be used by static callback functions
	myInput->callback(cb_myInput);

	//---The int input callback------------------------
	void ImpressionistUI::cb_myInput(Fl_Widget* o, void* v)
	{
		((ImpressionistUI*)(o->user_data()))->m_nMyInputValue=int( ((Fl_Int_Input *)o)->value() );
	}

//------------------------------------------------------------------------------------------------
*/

//------------------------------------- Help Functions --------------------------------------------

//------------------------------------------------------------
// This returns the UI, given the menu item.  It provides a
// link from the menu items to the UI
//------------------------------------------------------------
ImpressionistUI* ImpressionistUI::whoami(Fl_Menu_* o)	
{
	return ( (ImpressionistUI*)(o->parent()->user_data()) );
}


//--------------------------------- Callback Functions --------------------------------------------

//------------------------------------------------------------------
// Brings up a file chooser and then loads the chosen image
// This is called by the UI when the load image menu item is chosen
//------------------------------------------------------------------
void ImpressionistUI::cb_load_image(Fl_Menu_* o, void* v) 
{
	ImpressionistDoc *pDoc=whoami(o)->getDocument();

	char* newfile = fl_file_chooser("Open File?", "*.bmp", pDoc->getImageName() );
	if (newfile != NULL) {
		pDoc->loadImage(newfile);
	}
}
void ImpressionistUI::cb_load_mural_image(Fl_Menu_* o, void* v)
{
	ImpressionistDoc* pDoc = whoami(o)->getDocument();

	char* newfile = fl_file_chooser("Open File?", "*.bmp", pDoc->getImageName());
	if (newfile != NULL) {
	
		pDoc->loadMuralImage(newfile);
	}
}

//------------------------------------------------------------------
// Brings up a file chooser and then saves the painted image
// This is called by the UI when the save image menu item is chosen
//------------------------------------------------------------------
void ImpressionistUI::cb_save_image(Fl_Menu_* o, void* v) 
{
	ImpressionistDoc *pDoc=whoami(o)->getDocument();

	char* newfile = fl_file_chooser("Save File?", "*.bmp", "save.bmp" );
	if (newfile != NULL) {
		pDoc->saveImage(newfile);
	}
}

//-------------------------------------------------------------
// Brings up the paint dialog
// This is called by the UI when the brushes menu item
// is chosen
//-------------------------------------------------------------
void ImpressionistUI::cb_brushes(Fl_Menu_* o, void* v) 
{
	whoami(o)->m_brushDialog->show();
}

//------------------------------------------------------------
// Clears the paintview canvas.
// Called by the UI when the clear canvas menu item is chosen
//------------------------------------------------------------
void ImpressionistUI::cb_clear_canvas(Fl_Menu_* o, void* v)
{
	ImpressionistDoc* pDoc=whoami(o)->getDocument();

	pDoc->clearCanvas();
}

//------------------------------------------------------------
// Causes the Impressionist program to exit
// Called by the UI when the quit menu item is chosen
//------------------------------------------------------------
void ImpressionistUI::cb_exit(Fl_Menu_* o, void* v) 
{
	whoami(o)->m_mainWindow->hide();
	whoami(o)->m_brushDialog->hide();

}

void ImpressionistUI::cb_undo(Fl_Menu_* o, void* v)
{
	ImpressionistDoc* pDoc = whoami(o)->getDocument();
	pDoc->undo();
}

void ImpressionistUI::cb_swap(Fl_Menu_* o, void* v)
{
	ImpressionistDoc* pDoc = whoami(o)->getDocument();
	pDoc->swap();
}


void ImpressionistUI::cb_dissolveDialog(Fl_Menu_* o, void* v)
{
	whoami(o)->m_DissolveDialog->show();
}
void ImpressionistUI::cb_paintingRGBDialog(Fl_Menu_* o, void* v)
{
	whoami(o)->m_RGBSettingDialog->show();
	ImpressionistDoc* pDoc = whoami(o)->getDocument();
	pDoc->updatePaintingCopy();
	pDoc->m_pUI->setRGB(0, 0, 0);
}
void ImpressionistUI::cb_dissolve_upload(Fl_Widget* o, void* v)
{
	ImpressionistDoc* pDoc = ((ImpressionistUI*)(o->user_data()))->getDocument();
	unsigned char* data = nullptr;
	int	width = 0, height = 0;

	char* bmpFile = fl_file_chooser("Open File?", "*.bmp", pDoc->getImageName());
	if (bmpFile != NULL) {
		pDoc->loadDissolveImage(bmpFile);
	}
}

void ImpressionistUI::cb_dissolve(Fl_Widget* o, void* v)
{
	ImpressionistUI* pUI = ((ImpressionistUI*)(o->user_data()));
	ImpressionistDoc* pDoc = pUI->getDocument();
	pUI->m_paintView->sendDissolveEvent();
}

void ImpressionistUI::cb_videoDialog(Fl_Menu_* o, void* v)
{
	whoami(o)->m_VideoDialog->show();
}

void ImpressionistUI::cb_video_upload(Fl_Widget* o, void* v)
{
	ImpressionistDoc* pDoc = ((ImpressionistUI*)(o->user_data()))->getDocument();
	unsigned char* data = nullptr;
	char* bmpFile = fl_file_chooser("Open File?", "*.bmp", pDoc->getImageName());
	if (bmpFile != NULL) {
		pDoc->loadGradientImage(bmpFile);
	}
}

void ImpressionistUI::cb_video_paint(Fl_Widget* o, void* v)
{
	
}

void ImpressionistUI::cb_switchImage(Fl_Menu_* o, void* v)
{
	ImpressionistUI* m_pUI = whoami(o);
	ImpressionistDoc* pDoc = m_pUI->getDocument();

	int type = (int)v;
	switch (type)
	{
	case DISPLAY_ORIGINAL:
		if (pDoc->m_ucBitmap)
		{
			pDoc->m_ucDisplayMap = pDoc->m_ucBitmap;
			m_pUI->m_origView->refresh();
		}
		break;
	case DISPLAY_EDGE:
		if (pDoc->m_ucEdgeImg)
		{
			pDoc->m_ucDisplayMap = pDoc->m_ucEdgeImg;
			m_pUI->m_origView->refresh();
		}
		break;
	case DISPLAY_ANOTHER:
		if (pDoc->m_ucGradientImg)
		{
			pDoc->m_ucDisplayMap = pDoc->m_ucGradientImg;
			m_pUI->m_origView->refresh();
		}
		break;
	default:
		break;
	}
}

void ImpressionistUI::cb_user_edge_upload(Fl_Menu_* o, void* v)
{
	ImpressionistDoc* pDoc = whoami(o)->getDocument();
	unsigned char* data = nullptr;
	char* bmpFile = fl_file_chooser("Open File?", "*.bmp", pDoc->getImageName());
	if (bmpFile != NULL) {
		pDoc->loadEdgeImage(bmpFile);
	}

}
void ImpressionistUI::cb_user_gradient_upload(Fl_Menu_* o, void* v)
{
	ImpressionistDoc* pDoc = whoami(o)->getDocument();
	unsigned char* data = nullptr;
	char* bmpFile = fl_file_chooser("Open File?", "*.bmp", pDoc->getImageName());
	if (bmpFile != NULL) {
		pDoc->loadGradientImage(bmpFile);
	}
}

void ImpressionistUI::cb_user_alpha_upload(Fl_Widget* o, void* v)
{
	ImpressionistDoc* pDoc = ((ImpressionistUI*)(o->user_data()))->getDocument();
	unsigned char* data = nullptr;
	char* bmpFile = fl_file_chooser("Open File?", "*.bmp", pDoc->getImageName());
	if (bmpFile != NULL) {
		pDoc->loadAlphaImg(bmpFile);
	}
}

void ImpressionistUI::cb_enableEdgeClipping(Fl_Widget* o, void* v)
{
	ImpressionistUI* pUI = ((ImpressionistUI*)(o->user_data()));
	ImpressionistDoc* pDoc = pUI->getDocument();
	bool edgeClipping = bool(((Fl_Check_Button*)o)->value());
	pDoc->SetEdgeClipping(edgeClipping);
}

void ImpressionistUI::cb_edgeThresholdSlides(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_nEdgeThreshold = int(((Fl_Slider*)o)->value());
}

void ImpressionistUI::cb_detectEdge(Fl_Widget* o, void* v)
{
	ImpressionistUI* pUI = ((ImpressionistUI*)(o->user_data()));
	pUI->getDocument()->detectEdge(pUI->m_nEdgeThreshold);
}

void ImpressionistUI::cb_brushRGBsetting(Fl_Menu_* o, void* v)
{
	whoami(o)->m_BrushRGBDialog->show();
}
void ImpressionistUI::cb_convDialog(Fl_Menu_* o, void* v)
{
	whoami(o)->m_ConvDialog->show();
}

void ImpressionistUI::cb_input_kernel(Fl_Widget* o, void* v)
{
	ImpressionistUI* pUI = (ImpressionistUI*)(o->user_data());
	strcpy(pUI->m_ConvKernel, (char*)((Fl_Input*)o)->value());
	
}

void ImpressionistUI::cb_enable_normalized_kernel(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_bNormalizedKernel = bool(((Fl_Check_Button*)o)->value());
}

void ImpressionistUI::cb_kernel_apply(Fl_Widget* o, void* v)
{
	ImpressionistUI* pUI = (ImpressionistUI*)(o->user_data());
	if (pUI->parseKernelStr()) {
		pUI->m_paintView->sendConvEvent();
	}
}

void ImpressionistUI::cb_enableUserGradient(Fl_Widget* o, void* v)
{
	ImpressionistUI* pUI = ((ImpressionistUI*)(o->user_data()));
	ImpressionistDoc* pDoc = pUI->getDocument();
	if (pDoc->m_ucGradientImg == nullptr) {
		fl_alert("You have not uploaded gradient image!");
		pUI->m_UserGradientCheckButton->value(false);
		return;
	}
	bool userGradient = bool(((Fl_Check_Button*)o)->value());
	pDoc->SetUserGradient(userGradient);
}





//-----------------------------------------------------------
// Brings up an about dialog box
// Called by the UI when the about menu item is chosen
//-----------------------------------------------------------
void ImpressionistUI::cb_about(Fl_Menu_* o, void* v) 
{
	fl_message("Impressionist FLTK version for CS341, Spring 2002");
}

//------- UI should keep track of the current for all the controls for answering the query from Doc ---------
//-------------------------------------------------------------
// Sets the type of brush to use to the one chosen in the brush 
// choice.  
// Called by the UI when a brush is chosen in the brush choice
//-------------------------------------------------------------
void ImpressionistUI::cb_brushChoice(Fl_Widget* o, void* v)
{
	ImpressionistUI* pUI=((ImpressionistUI *)(o->user_data()));
	ImpressionistDoc* pDoc=pUI->getDocument();

	int type=(int)v;

	if (type == BRUSH_LINES || type == BRUSH_SCATTERED_LINES)
	{
		pUI->m_LineWidthSlider->activate();
		pUI->m_LineAngleSlider->activate();
		pUI->m_StrokeDirectionChoice->activate();
	}
	else {
		pUI->m_LineWidthSlider->deactivate();
		pUI->m_LineAngleSlider->deactivate();
		pUI->m_StrokeDirectionChoice->deactivate();
	}

	pDoc->setBrushType(type);
}

void ImpressionistUI::cb_strokeDirectionChoice(Fl_Widget* o, void* v)
{
	ImpressionistUI* pUI = ((ImpressionistUI*)(o->user_data()));
	ImpressionistDoc* pDoc = pUI->getDocument();
	int type = (int)v;
	pDoc->setStrokeDirectionType(type);
}

void ImpressionistUI::cb_enableRandomizedAutoPaintSize(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_bRandAutoPaintSize = bool(((Fl_Check_Button*)o)->value());
}

//------------------------------------------------------------
// Clears the paintview canvas.
// Called by the UI when the clear canvas button is pushed
//------------------------------------------------------------
void ImpressionistUI::cb_clear_canvas_button(Fl_Widget* o, void* v)
{
	ImpressionistDoc * pDoc = ((ImpressionistUI*)(o->user_data()))->getDocument();

	pDoc->clearCanvas();
}

void ImpressionistUI::cb_autoPaintEvent(Fl_Widget* o, void* v)
{
	ImpressionistUI* pUI = ((ImpressionistUI*)(o->user_data()));
	pUI->m_paintView->sendAutoPaintEvent();
}

void ImpressionistUI::cb_autoPaintSpaceSlides(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_nAutoPaintSpace = int(((Fl_Slider*)o)->value());
}
//-----------------------------------------------------------
// Updates the brush size to use from the value of the size
// slider
// Called by the UI when the size slider is moved
//-----------------------------------------------------------
void ImpressionistUI::cb_redSlides(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_dRed = double(((Fl_Slider*)o)->value());
	ImpressionistUI* pUI = ((ImpressionistUI*)(o->user_data()));
	pUI->m_paintView->send_RGB_SettingEvent();
}
void ImpressionistUI::cb_greenSlides(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_dGreen = double(((Fl_Slider*)o)->value());
	ImpressionistUI* pUI = ((ImpressionistUI*)(o->user_data()));
	pUI->m_paintView->send_RGB_SettingEvent();
}
void ImpressionistUI::cb_blueSlides(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_dBlue = double(((Fl_Slider*)o)->value());
	ImpressionistUI* pUI = ((ImpressionistUI*)(o->user_data()));
	pUI->m_paintView->send_RGB_SettingEvent();
}
void ImpressionistUI::cb_sizeSlides(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_nSize = int(((Fl_Slider*)o)->value());
}

void ImpressionistUI::cb_lineWidthSlides(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_nLineWidth = int(((Fl_Slider*)o)->value());
}

void ImpressionistUI::cb_lineAngleSlides(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_nLineAngle = int(((Fl_Slider*)o)->value());
}

void ImpressionistUI::cb_alphaSlides(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_dAlpha = double(((Fl_Slider*)o)->value());
}
void ImpressionistUI::cb_dissolveRatioSlides(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_dDissolveRatio = double(((Fl_Slider*)o)->value());
}

void  ImpressionistUI::cb_brushRGBchooser(Fl_Widget* o, void* v)
{
	((ImpressionistUI*)(o->user_data()))->m_nBrushColorR = double(((Fl_Color_Chooser*)o)->r());
	((ImpressionistUI*)(o->user_data()))->m_nBrushColorG = double(((Fl_Color_Chooser*)o)->g());
	((ImpressionistUI*)(o->user_data()))->m_nBrushColorB = double(((Fl_Color_Chooser*)o)->b());


}
void ImpressionistUI::cb_paintlyDialog(Fl_Menu_* o, void* v)
{
	whoami(o)->m_PaintlyDialog->show();
}
//---------------------------------- per instance functions --------------------------------------

//------------------------------------------------
// Return the ImpressionistDoc used
//------------------------------------------------
ImpressionistDoc* ImpressionistUI::getDocument()
{
	return m_pDoc;
}

//------------------------------------------------
// Draw the main window
//------------------------------------------------
void ImpressionistUI::show() {
	m_mainWindow->show();
	m_paintView->show();
	m_origView->show();
}

//------------------------------------------------
// Change the paint and original window sizes to 
// w by h
//------------------------------------------------
void ImpressionistUI::resize_windows(int w, int h) {
	m_paintView->size(w,h);
	m_origView->size(w,h);
}

bool ImpressionistUI::parseKernelStr()
{
	std::string input{ m_ConvKernel };
	std::vector<double>kernelVec;
	char del = ' ';
	std::vector<double> nums{};
	std::stringstream sstream(input);
	std::string num;
	while (std::getline(sstream, num, del))
		nums.push_back(std::stod(num));
	int size = sqrt(nums.size());
	if (size * size != nums.size()) {
		return false;
	}
	m_UserKernelMat.clear();
	m_UserKernelMat.reserve(size);
	for (size_t i = 0; i < size; i++)
	{
		std::vector<double> row(size, 0);
		for (size_t j = 0; j < size; j++) {
			row[j] = nums[i * size + j];
		}
		m_UserKernelMat.push_back(row);
	}
	return true;
}

//------------------------------------------------ 
// Set the ImpressionistDoc used by the UI to 
// communicate with the brushes 
//------------------------------------------------
void ImpressionistUI::setDocument(ImpressionistDoc* doc)
{
	m_pDoc = doc;

	m_origView->m_pDoc = doc;
	m_paintView->m_pDoc = doc;
}

//------------------------------------------------
// Return the brush size
//------------------------------------------------
int ImpressionistUI::getSize()
{
	return m_nSize;
}

int ImpressionistUI::getLineWidth()
{
	return m_nLineWidth;
}

int ImpressionistUI::getLineAngle()
{
	return m_nLineAngle;
}

double ImpressionistUI::getAlpha()
{
	return m_dAlpha;
}
double ImpressionistUI::getRed()
{
	return m_dRed;
}
double ImpressionistUI::getGreen()
{
	return m_dGreen;
}
double ImpressionistUI::getBlue ()
{
	return m_dBlue;
}
double ImpressionistUI::getBrushR()
{
	return m_nBrushColorR;
}
double ImpressionistUI::getBrushG()
{
	return m_nBrushColorG;
}
double ImpressionistUI::getBrushB()
{
	return m_nBrushColorB;
}
double ImpressionistUI::getDissolveRatio()
{
	return m_dDissolveRatio;
}

int ImpressionistUI::getAutoPaintSpace()
{
	return m_nAutoPaintSpace;
}

bool ImpressionistUI::getRandAutoSize()
{
	return m_bRandAutoPaintSize;
}

bool ImpressionistUI::getEnableNormalizedKernel()
{
	return m_bNormalizedKernel;
}

const std::vector<std::vector<double>>& ImpressionistUI::getUserKernelMat()
{
	return m_UserKernelMat;
}

//-------------------------------------------------
// Set the brush size
//-------------------------------------------------
void ImpressionistUI::setSize(int size)
{
	m_nSize = size;

	if (size <= 40)
		m_BrushSizeSlider->value(m_nSize);
}

void ImpressionistUI::setLineWidth(int lineWidth)
{
	m_nLineWidth = lineWidth;

	if (m_nLineWidth <= 40)
		m_LineWidthSlider->value(lineWidth);
}

void ImpressionistUI::setLineAngle(int lineAngle)
{
	m_nLineAngle = lineAngle;

	if (m_nLineAngle <= 359)
		m_LineAngleSlider->value(lineAngle);
}

void ImpressionistUI::setAlpha(double alpha)
{
	m_dAlpha = alpha;

	if (m_dAlpha <= 1.00&&m_dAlpha>=0)
		m_AlphaSlider->value(m_dAlpha);
}
void ImpressionistUI::setRGB(double red, double green, double blue) 
{
	m_dRed = red; m_dBlue = blue; m_dGreen = green;
	if ((m_dRed <= 100 && m_dGreen <= 100 && m_dBlue <= 100)&& (m_dRed >= -100 && m_dGreen >= -100 && m_dBlue >= -100))
	{
		m_RedSlider->value(red);
		m_GreenSlider->value(green);
		m_BlueSlider->value(blue);
	}

}
void ImpressionistUI::setBrushRGB(double red, double green, double blue)
{
	m_nBrushColorR = red;
	m_nBrushColorG = green;
	m_nBrushColorB = blue;
	if (m_nBrushColorR <= 1.00 && m_nBrushColorG <= 1.00 && m_nBrushColorB <= 1.00 && m_nBrushColorR >= 0.00 && m_nBrushColorG >= 0.00 && m_nBrushColorB >= 0.00)
		m_BrushColorChooser->rgb(m_nBrushColorR, m_nBrushColorG, m_nBrushColorB);
}
void ImpressionistUI::setDissolveRatio(double ratio)
{
	m_dDissolveRatio = ratio;

	if (m_dDissolveRatio <= 1.00)
		m_DissolveRatioSlider->value(ratio);
}
// Main menu definition
Fl_Menu_Item ImpressionistUI::menuitems[] = {
	{ "&File",		0, 0, 0, FL_SUBMENU },
		{ "&Load Image...",	FL_ALT + 'l', (Fl_Callback *)ImpressionistUI::cb_load_image },
		{ "&Save Image...",	FL_ALT + 's', (Fl_Callback *)ImpressionistUI::cb_save_image },
		{ "&Brushes...",	FL_ALT + 'b', (Fl_Callback *)ImpressionistUI::cb_brushes }, 
		{ "&Clear Canvas",	FL_ALT + 'c', (Fl_Callback *)ImpressionistUI::cb_clear_canvas, 0, FL_MENU_DIVIDER },
		{ "&Colors",		FL_ALT + 'k', (Fl_Callback*)ImpressionistUI::cb_brushRGBsetting },
		{ "&Paintly",		FL_ALT + 'p', (Fl_Callback*)ImpressionistUI::cb_paintlyDialog },
		{ "&Load Edge Image...",	FL_ALT + 'e', (Fl_Callback*)ImpressionistUI::cb_user_edge_upload },
		{ "&Load Mural Image",		FL_ALT + 'm', (Fl_Callback*)ImpressionistUI::cb_load_mural_image },
		{ "&Load Another Image...",	FL_ALT + 'a', (Fl_Callback*)ImpressionistUI::cb_user_gradient_upload },
		{ "&Quit",					FL_ALT + 'q', (Fl_Callback*)ImpressionistUI::cb_exit },
	{ 0 },
	{ "&Display",		0, 0, 0, FL_SUBMENU },
		{ "&Original Image",			FL_SHIFT + 'o', (Fl_Callback*)ImpressionistUI::cb_switchImage, (void *)DISPLAY_ORIGINAL },
		{ "&Edge Image",				FL_SHIFT + 'e', (Fl_Callback*)ImpressionistUI::cb_switchImage, (void*)DISPLAY_EDGE },
		{ "&Another Image",				FL_SHIFT + 'a', (Fl_Callback*)ImpressionistUI::cb_switchImage, (void*)DISPLAY_ANOTHER },
		{ 0 },
	{ "&Help",		0, 0, 0, FL_SUBMENU },
		{ "&About",			FL_ALT + 'a', (Fl_Callback *)ImpressionistUI::cb_about },
		{ 0 },
	{ "&Utils",		0, 0, 0, FL_SUBMENU },
		{ "&Undo",			FL_ALT + 'u', (Fl_Callback*)ImpressionistUI::cb_undo },
		{ "&Swap",			FL_ALT + 's', (Fl_Callback*)ImpressionistUI::cb_swap },
		{ "&Dissolve...",	FL_ALT + 'd', (Fl_Callback*)ImpressionistUI::cb_dissolveDialog },
		{ "&Video...",		FL_ALT + 'v', (Fl_Callback*)ImpressionistUI::cb_videoDialog },
		{ "&Convolution...",FL_ALT + 'c', (Fl_Callback*)ImpressionistUI::cb_convDialog },
		{ "&RGB Setting",	FL_ALT + 'w', (Fl_Callback*)ImpressionistUI::cb_paintingRGBDialog },
		{ 0 },

	{ 0 }
};

// Brush choice menu definition
Fl_Menu_Item ImpressionistUI::brushTypeMenu[NUM_BRUSH_TYPE+1] = {
  {"Points",			FL_ALT+'p', (Fl_Callback *)ImpressionistUI::cb_brushChoice, (void *)BRUSH_POINTS},
  {"Lines",				FL_ALT+'l', (Fl_Callback *)ImpressionistUI::cb_brushChoice, (void *)BRUSH_LINES},
  {"Circles",			FL_ALT+'c', (Fl_Callback *)ImpressionistUI::cb_brushChoice, (void *)BRUSH_CIRCLES},
  {"Triangles",			FL_ALT+'t', (Fl_Callback*)ImpressionistUI::cb_brushChoice, (void*)BRUSH_TRIANGLE},
  {"Scattered Points",	FL_ALT+'q', (Fl_Callback *)ImpressionistUI::cb_brushChoice, (void *)BRUSH_SCATTERED_POINTS},
  {"Scattered Lines",	FL_ALT+'m', (Fl_Callback *)ImpressionistUI::cb_brushChoice, (void *)BRUSH_SCATTERED_LINES},
  {"Scattered Circles",	FL_ALT+'d', (Fl_Callback*)ImpressionistUI::cb_brushChoice, (void*)BRUSH_SCATTERED_CIRCLES},
  {"Blur",				FL_ALT+'b', (Fl_Callback*)ImpressionistUI::cb_brushChoice, (void*)BRUSH_BLUR},
  {"Sharpen",			FL_ALT+'s', (Fl_Callback*)ImpressionistUI::cb_brushChoice, (void*)BRUSH_SHARPEN},
  {"Alpha Mapped",		FL_ALT+'a', (Fl_Callback*)ImpressionistUI::cb_brushChoice, (void*)BRUSH_ALPHA},
  {"Warp Brush",		FL_ALT+'w', (Fl_Callback*)ImpressionistUI::cb_brushChoice, (void*)BRUSH_WARP},

	{0}
};

// Stroke direction choice menu definition
Fl_Menu_Item ImpressionistUI::strokeDirectionMenu[NUM_STROKE_DIRECTION + 1] = {
  {"Slider/Right Mouse",	FL_ALT + 's', (Fl_Callback*)ImpressionistUI::cb_strokeDirectionChoice, (void*)STROKE_SLIDER_RIGHT_MOUSE},
  {"Gradient",				FL_ALT + 'g', (Fl_Callback*)ImpressionistUI::cb_strokeDirectionChoice, (void*)STROKE_GRADIENT},
  {"Brush Direction",		FL_ALT + 'b', (Fl_Callback*)ImpressionistUI::cb_strokeDirectionChoice, (void*)STROKE_BRUSH_DIRECTION},
  {0}
};


//----------------------------------------------------
// Constructor.  Creates all of the widgets.
// Add new widgets here
//----------------------------------------------------
ImpressionistUI::ImpressionistUI() {
	// Create the main window
	m_mainWindow = new Fl_Window(600, 300, "Impressionist");
		m_mainWindow->user_data((void*)(this));	// record self to be used by static callback functions
		// install menu bar
		m_menubar = new Fl_Menu_Bar(0, 0, 600, 25);
		m_menubar->menu(menuitems);

		// Create a group that will hold two sub windows inside the main
		// window
		Fl_Group* group = new Fl_Group(0, 25, 600, 275);

			// install paint view window
			m_paintView = new PaintView(300, 25, 300, 275, "This is the paint view");//0jon
			m_paintView->box(FL_DOWN_FRAME);

			// install original view window
			m_origView = new OriginalView(0, 25, 300, 275, "This is the orig view");//300jon
			m_origView->box(FL_DOWN_FRAME);
			m_origView->deactivate();

		group->end();
		Fl_Group::current()->resizable(group);
    m_mainWindow->end();

	// init values

	m_nSize = 10;
	m_nLineWidth = 1;
	m_nLineAngle = 0;
	m_dAlpha = 1.00;
	m_dDissolveRatio = 0.00;
	m_dRed = 0.00;
	m_dGreen = 0.00;
	m_dBlue = 0.00;
	m_nBrushColorR = 1.00;
	m_nBrushColorG = 1.00;
	m_nBrushColorB = 1.00;
	m_bRandAutoPaintSize = true;
	m_nAutoPaintSpace = 1;
	m_bNormalizedKernel = false;
	m_nEdgeThreshold = 100;
	m_ConvKernel = new char[1000];
	memset(m_ConvKernel, 0, 1000);
	strcpy(m_ConvKernel, "0 0 0 0 1.00 0 0 0 0");


	// brush dialog definition
	m_brushDialog = new Fl_Window(400, 325, "Brush Dialog");
		// Add a brush type choice to the dialog
		m_BrushTypeChoice = new Fl_Choice(50,10,150,25,"&Brush");
		m_BrushTypeChoice->user_data((void*)(this));	// record self to be used by static callback functions
		m_BrushTypeChoice->menu(brushTypeMenu);
		m_BrushTypeChoice->callback(cb_brushChoice);

		m_ClearCanvasButton = new Fl_Button(240,10,150,25,"&Clear Canvas");
		m_ClearCanvasButton->user_data((void*)(this));
		m_ClearCanvasButton->callback(cb_clear_canvas_button);

		m_StrokeDirectionChoice = new Fl_Choice(114, 40, 150, 25, "&Stroke Direction");
		m_StrokeDirectionChoice->user_data((void*)(this));	// record self to be used by static callback functions
		m_StrokeDirectionChoice->menu(strokeDirectionMenu);
		m_StrokeDirectionChoice->callback(cb_strokeDirectionChoice);
		m_StrokeDirectionChoice->deactivate();

		// Add brush size slider to the dialog 
		m_BrushSizeSlider = new Fl_Value_Slider(10, 80, 300, 20, "Size");
		m_BrushSizeSlider->user_data((void*)(this));	// record self to be used by static callback functions
		m_BrushSizeSlider->type(FL_HOR_NICE_SLIDER);
		m_BrushSizeSlider->labelfont(FL_COURIER);
		m_BrushSizeSlider->labelsize(12);
		m_BrushSizeSlider->minimum(1);
		m_BrushSizeSlider->maximum(40);
		m_BrushSizeSlider->step(1);
		m_BrushSizeSlider->value(m_nSize);
		m_BrushSizeSlider->align(FL_ALIGN_RIGHT);
		m_BrushSizeSlider->callback(cb_sizeSlides);

		// Add line width slider to the dialog 
		m_LineWidthSlider = new Fl_Value_Slider(10, 110, 300, 20, "Line Width");
		m_LineWidthSlider->user_data((void*)(this));	// record self to be used by static callback functions
		m_LineWidthSlider->type(FL_HOR_NICE_SLIDER);
		m_LineWidthSlider->labelfont(FL_COURIER);
		m_LineWidthSlider->labelsize(12);
		m_LineWidthSlider->minimum(1);
		m_LineWidthSlider->maximum(40);
		m_LineWidthSlider->step(1);
		m_LineWidthSlider->value(m_nLineWidth);
		m_LineWidthSlider->align(FL_ALIGN_RIGHT);
		m_LineWidthSlider->callback(cb_lineWidthSlides);
		m_LineWidthSlider->deactivate();

		// Add line angle slider to the dialog 
		m_LineAngleSlider = new Fl_Value_Slider(10, 140, 300, 20, "Line Angle");
		m_LineAngleSlider->user_data((void*)(this));	// record self to be used by static callback functions
		m_LineAngleSlider->type(FL_HOR_NICE_SLIDER);
		m_LineAngleSlider->labelfont(FL_COURIER);
		m_LineAngleSlider->labelsize(12);
		m_LineAngleSlider->minimum(0);
		m_LineAngleSlider->maximum(359);
		m_LineAngleSlider->step(1);
		m_LineAngleSlider->value(m_nLineAngle);
		m_LineAngleSlider->align(FL_ALIGN_RIGHT);
		m_LineAngleSlider->callback(cb_lineAngleSlides);
		m_LineAngleSlider->deactivate();

		// Add alpha slider to the dialog 
		m_AlphaSlider = new Fl_Value_Slider(10, 170, 300, 20, "Alpha");
		m_AlphaSlider->user_data((void*)(this));	// record self to be used by static callback functions
		m_AlphaSlider->type(FL_HOR_NICE_SLIDER);
		m_AlphaSlider->labelfont(FL_COURIER);
		m_AlphaSlider->labelsize(12);
		m_AlphaSlider->minimum(0.00);
		m_AlphaSlider->maximum(1.00);
		m_AlphaSlider->step(0.01);
		m_AlphaSlider->value(m_dAlpha);
		m_AlphaSlider->align(FL_ALIGN_RIGHT);
		m_AlphaSlider->callback(cb_alphaSlides);

		m_AutoPaintSpaceSlider = new Fl_Value_Slider(60, 200, 120, 20, "Spacing");
		m_AutoPaintSpaceSlider->user_data((void*)(this));	// record self to be used by static callback functions
		m_AutoPaintSpaceSlider->type(FL_HOR_NICE_SLIDER);
		m_AutoPaintSpaceSlider->labelfont(FL_COURIER);
		m_AutoPaintSpaceSlider->labelsize(12);
		m_AutoPaintSpaceSlider->minimum(1);
		m_AutoPaintSpaceSlider->maximum(16);
		m_AutoPaintSpaceSlider->step(1);
		m_AutoPaintSpaceSlider->value(m_nAutoPaintSpace);
		m_AutoPaintSpaceSlider->align(FL_ALIGN_LEFT);
		m_AutoPaintSpaceSlider->callback(cb_autoPaintSpaceSlides);

		m_EnableRandomizedAutoPaintSizeButton = new Fl_Check_Button(195, 200, 150, 25, "Random Size");
		m_EnableRandomizedAutoPaintSizeButton->value(m_bRandAutoPaintSize);
		m_EnableRandomizedAutoPaintSizeButton->user_data((void*)(this));
		m_EnableRandomizedAutoPaintSizeButton->callback(cb_enableRandomizedAutoPaintSize);

		m_AutoPaintButton = new Fl_Button(310, 200, 80, 25, "&Auto Paint");
		m_AutoPaintButton->user_data((void*)(this));
		m_AutoPaintButton->callback(cb_autoPaintEvent);


		m_UserGradientCheckButton = new Fl_Check_Button(180, 230, 150, 25, "&Another Gradient");
		m_UserGradientCheckButton->user_data((void*)(this));
		m_UserGradientCheckButton->callback(cb_enableUserGradient);

		
		m_UploadAlphaImgButton = new Fl_Button(10, 230, 160, 25, "&Upload Alpha Image");
		m_UploadAlphaImgButton->user_data((void*)(this));
		m_UploadAlphaImgButton->callback(cb_user_alpha_upload);

		m_enableEdgeClippingButton = new Fl_Check_Button(5, 260, 110, 25, "&Edge Clipping");
		m_enableEdgeClippingButton->user_data((void*)(this));
		m_enableEdgeClippingButton->callback(cb_enableEdgeClipping);

		m_edgeThresholdSlider = new Fl_Value_Slider(215, 260, 120, 20, "Edge Threshold");
		m_edgeThresholdSlider->user_data((void*)(this));	// record self to be used by static callback functions
		m_edgeThresholdSlider->type(FL_HOR_NICE_SLIDER);
		m_edgeThresholdSlider->labelfont(FL_COURIER);
		m_edgeThresholdSlider->labelsize(12);
		m_edgeThresholdSlider->minimum(0);
		m_edgeThresholdSlider->maximum(500);
		m_edgeThresholdSlider->step(10);
		m_edgeThresholdSlider->value(m_nEdgeThreshold);
		m_edgeThresholdSlider->align(FL_ALIGN_LEFT);
		m_edgeThresholdSlider->callback(cb_edgeThresholdSlides);

		m_detectEdgeButton = new Fl_Button(345, 260, 50, 25, "&Detect");
		m_detectEdgeButton->user_data((void*)(this));
		m_detectEdgeButton->callback(cb_detectEdge);



	m_brushDialog->end();

	m_RGBSettingDialog=new Fl_Window(430, 325, "RGB Setting Dialog");
		m_RedSlider = new Fl_Value_Slider(10, 40, 300, 20, "Red");
		m_RedSlider->user_data((void*)(this));	// record self to be used by static callback functions
		m_RedSlider->type(FL_HOR_NICE_SLIDER);
		m_RedSlider->labelfont(FL_COURIER);
		m_RedSlider->labelsize(12);
		m_RedSlider->minimum(-100);
		m_RedSlider->maximum(100);
		m_RedSlider->step(0.01);
		m_RedSlider->value(m_dRed);
		m_RedSlider->align(FL_ALIGN_RIGHT);
		m_RedSlider->callback(cb_redSlides);

		m_GreenSlider = new Fl_Value_Slider(10, 70, 300, 20, "Green");
		m_GreenSlider->user_data((void*)(this));	// record self to be used by static callback functions
		m_GreenSlider->type(FL_HOR_NICE_SLIDER);
		m_GreenSlider->labelfont(FL_COURIER);
		m_GreenSlider->labelsize(12);
		m_GreenSlider->minimum(-100);
		m_GreenSlider->maximum(100);
		m_GreenSlider->step(0.01);
		m_GreenSlider->value(m_dGreen);
		m_GreenSlider->align(FL_ALIGN_RIGHT);
		m_GreenSlider->callback(cb_greenSlides);		
		
		m_BlueSlider = new Fl_Value_Slider(10, 100, 300, 20, "Blue");
		m_BlueSlider->user_data((void*)(this));	// record self to be used by static callback functions
		m_BlueSlider->type(FL_HOR_NICE_SLIDER);
		m_BlueSlider->labelfont(FL_COURIER);
		m_BlueSlider->labelsize(12);
		m_BlueSlider->minimum(-100);
		m_BlueSlider->maximum(100);
		m_BlueSlider->step(0.01);
		m_BlueSlider->value(m_dBlue);
		m_BlueSlider->align(FL_ALIGN_RIGHT);
		m_BlueSlider->callback(cb_blueSlides);
	m_RGBSettingDialog->end();
		
	m_DissolveDialog = new Fl_Window(430, 325, "Dissolve Dialog");
		m_DissolveRatioSlider = new Fl_Value_Slider(10, 40, 300, 20, "Dissolve Ratio");
		m_DissolveRatioSlider->user_data((void*)(this));	// record self to be used by static callback functions
		m_DissolveRatioSlider->type(FL_HOR_NICE_SLIDER);
		m_DissolveRatioSlider->labelfont(FL_COURIER);
		m_DissolveRatioSlider->labelsize(12);
		m_DissolveRatioSlider->minimum(0.00);
		m_DissolveRatioSlider->maximum(1.00);
		m_DissolveRatioSlider->step(0.01);
		m_DissolveRatioSlider->value(m_dDissolveRatio);
		m_DissolveRatioSlider->align(FL_ALIGN_RIGHT);
		m_DissolveRatioSlider->callback(cb_dissolveRatioSlides);

		m_DissolveUploadButton = new Fl_Button(10, 10, 150, 25, "&Upload an image");
		m_DissolveUploadButton->user_data((void*)(this));
		m_DissolveUploadButton->callback(cb_dissolve_upload);

		m_DissolveButton = new Fl_Button(240, 10, 150, 25, "&Dissolve");
		m_DissolveButton->user_data((void*)(this));
		m_DissolveButton->callback(cb_dissolve);
	m_DissolveDialog->end();
	m_VideoDialog = new Fl_Window(430, 325, "Video Dialog");
		m_VideoUploadButton = new Fl_Button(10, 10, 150, 25, "&Upload a video");
		m_VideoUploadButton->user_data((void*)(this));
		m_VideoUploadButton->callback(cb_video_upload);

		m_VideoPaintButton = new Fl_Button(240, 10, 150, 25, "&Generate");
		m_VideoPaintButton->user_data((void*)(this));
		m_VideoPaintButton->callback(cb_video_paint);
	m_VideoDialog->end();
	
	m_ConvDialog = new Fl_Window(430, 325, "Convolution Dialog");
		m_ConvInput = new Fl_Input(160, 10, 150, 75, "Input Kernel");
		m_ConvInput->value(m_ConvKernel);
		m_ConvInput->user_data((void*)(this));
		m_ConvInput->callback(cb_input_kernel);
		m_NormalizedKernelCehckButton = new Fl_Check_Button(10, 90, 150, 25, "&Normalized Kernel");
		m_NormalizedKernelCehckButton->user_data((void*)(this));
		m_NormalizedKernelCehckButton->value(m_bNormalizedKernel);
		m_NormalizedKernelCehckButton->callback(cb_enable_normalized_kernel);
		
		m_kernelApplyButton = new Fl_Button(240, 90, 150, 25, "&Apply");
		m_kernelApplyButton->user_data((void*)(this));
		m_kernelApplyButton->callback(cb_kernel_apply);
	m_ConvDialog->end();

	m_BrushRGBDialog = new Fl_Window(430, 325, "Brush RGB Setting Dialog");
		m_BrushColorChooser = new Fl_Color_Chooser(20, 20, 300,250, "Color Chooser");
		m_BrushColorChooser->user_data((void*)(this));
		m_BrushColorChooser->rgb(m_nBrushColorR, m_nBrushColorG, m_nBrushColorB);
		m_BrushColorChooser->callback(cb_brushRGBchooser);
	m_BrushRGBDialog->end();

	m_PaintlyDialog = new Fl_Window(400, 325, "Paintly Dialog");

	m_PaintlyDialog->end();
}
