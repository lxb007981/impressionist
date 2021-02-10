//
// impressionistUI.h
//
// The header file for the UI part
//

#ifndef ImpressionistUI_h
#define ImpressionistUI_h

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/fl_file_chooser.H>		// FLTK file chooser
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Value_Slider.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Light_Button.H>
#include<FL/Fl_Color_Chooser.H>

#include "Impressionist.h"
#include "OriginalView.h"
#include "PaintView.h"

#include "ImpBrush.h"

class ImpressionistUI {
public:
	ImpressionistUI();

	// The FLTK widgets
	Fl_Window*			m_mainWindow;
	Fl_Menu_Bar*		m_menubar;
								
	PaintView*			m_paintView;
	OriginalView*		m_origView;

// for brush dialog
	Fl_Window*			m_brushDialog;
	Fl_Window*			m_DissolveDialog;
	Fl_Window*			m_VideoDialog;
	Fl_Window*			m_ConvDialog;
	Fl_Window*			m_BrushRGBDialog;
	Fl_Input*			m_ConvInput;
	Fl_Window*			m_RGBSettingDialog;
	Fl_Window*			m_PaintlyDialog;
	Fl_Choice*			m_BrushTypeChoice;
	Fl_Choice*			m_StrokeDirectionChoice;
	Fl_Color_Chooser*	m_BrushColorChooser;
	Fl_Slider*			m_BrushSizeSlider;
	Fl_Slider*			m_LineWidthSlider;
	Fl_Slider*			m_LineAngleSlider;
	Fl_Slider*			m_AlphaSlider;
	Fl_Slider*			m_RedSlider;
	Fl_Slider*			m_GreenSlider;
	Fl_Slider*			m_BlueSlider;
	Fl_Slider*			m_DissolveRatioSlider;
	Fl_Button*          m_ClearCanvasButton;
	Fl_Slider*			m_AutoPaintSpaceSlider;
	Fl_Button*			m_AutoPaintButton;
	Fl_Check_Button*	m_EnableRandomizedAutoPaintSizeButton;
	Fl_Check_Button*	m_UserGradientCheckButton;
	Fl_Check_Button*	m_enableEdgeClippingButton;

	Fl_Slider*			m_edgeThresholdSlider;
	Fl_Button*			m_detectEdgeButton;
	Fl_Button*			m_UploadAlphaImgButton;
	Fl_Button*			m_Swap;
	Fl_Button*			m_DissolveButton;
	Fl_Button*			m_DissolveUploadButton;
	Fl_Button*			m_MuralLoadButton;
	Fl_Button*			m_VideoUploadButton;	
	Fl_Button*			m_VideoPaintButton;
	Fl_Check_Button*	m_NormalizedKernelCehckButton;
	Fl_Button*			m_kernelApplyButton;


	
	


	// Member functions
	void				setDocument(ImpressionistDoc* doc);
	ImpressionistDoc*	getDocument();

	void				show();
	void				resize_windows(int w, int h);
	bool				parseKernelStr();

	// Interface to get attribute

	int					getSize();
	int					getLineWidth();
	int					getLineAngle();
	double				getAlpha();
	double				getRed();
	double				getGreen();
	double				getBlue();
	double				getBrushR();
	double				getBrushG();
	double				getBrushB();
	double				getDissolveRatio();
	int					getAutoPaintSpace();
	bool				getRandAutoSize();
	bool				getEnableNormalizedKernel();
	const std::vector<std::vector<double>>&	getUserKernelMat();
	void				setSize(int size);
	void				setLineWidth(int lineWidth);
	void				setLineAngle(int lineAngle);
	void				setAlpha(double alpha);
	void				setBrushRGB(double red, double green, double blue);
	void				setRGB(double red, double green, double blue);
	void				setDissolveRatio(double ratio);
private:
	ImpressionistDoc*	m_pDoc;		// pointer to document to communicate with the document

	// All attributes here
	int		m_nSize;
	int		m_nLineWidth;
	int		m_nLineAngle;
	double	m_dAlpha;
	double	m_dRed;
	double	m_dGreen;
	double	m_dBlue;
	double  m_nBrushColorR;
	double  m_nBrushColorG;
	double  m_nBrushColorB;
	double	m_dDissolveRatio;
	int		m_nAutoPaintSpace;
	int		m_nEdgeThreshold;
	bool	m_bRandAutoPaintSize;
	bool	m_bNormalizedKernel;
	char*	m_ConvKernel;
	std::vector<std::vector<double>> m_UserKernelMat;

	// Static class members
	static Fl_Menu_Item		menuitems[];
	static Fl_Menu_Item		brushTypeMenu[NUM_BRUSH_TYPE + 1];
	static Fl_Menu_Item		strokeDirectionMenu[NUM_STROKE_DIRECTION + 1];

	static ImpressionistUI*	whoami(Fl_Menu_* o);

	// All callbacks here.  Callbacks are declared 
	// static
	static void	cb_load_image(Fl_Menu_* o, void* v);
	static void	cb_load_mural_image(Fl_Menu_* o, void* v);
	static void	cb_save_image(Fl_Menu_* o, void* v);
	static void	cb_brushes(Fl_Menu_* o, void* v);
	static void	cb_clear_canvas(Fl_Menu_* o, void* v);
	static void	cb_exit(Fl_Menu_* o, void* v);
	static void	cb_about(Fl_Menu_* o, void* v);
	static void cb_undo(Fl_Menu_* o, void* v);
	static void	cb_brushChoice(Fl_Widget* o, void* v);
	static void	cb_clear_canvas_button(Fl_Widget* o, void* v);
	static void cb_autoPaintEvent(Fl_Widget* o, void* v);
	static void cb_autoPaintSpaceSlides(Fl_Widget* o, void* v);
	static void	cb_sizeSlides(Fl_Widget* o, void* v);
	static void cb_lineWidthSlides(Fl_Widget* o, void* v);
	static void cb_lineAngleSlides(Fl_Widget* o, void* v);
	static void cb_alphaSlides(Fl_Widget* o, void* v);
	static void cb_redSlides(Fl_Widget* o, void* v);
	static void cb_blueSlides(Fl_Widget* o, void* v);
	static void cb_greenSlides(Fl_Widget* o, void* v);
	static void cb_dissolveRatioSlides(Fl_Widget* o, void* v);
	static void cb_strokeDirectionChoice(Fl_Widget* o, void* v);
	static void cb_enableRandomizedAutoPaintSize(Fl_Widget* o, void* v);
	static void cb_swap(Fl_Menu_* o, void* v);
	static void cb_dissolveDialog(Fl_Menu_* o, void* v);
	static void cb_brushRGBsetting(Fl_Menu_* o, void* v);
	static void cb_paintingRGBDialog(Fl_Menu_* o, void* v);
	static void cb_dissolve_upload(Fl_Widget* o, void* v);
	static void cb_dissolve(Fl_Widget* o, void* v);
	static void cb_videoDialog(Fl_Menu_* o, void* v);
	static void cb_video_upload(Fl_Widget* o, void* v);
	static void cb_video_paint(Fl_Widget* o, void* v);
	static void cb_switchImage(Fl_Menu_* o, void* v);
	static void cb_enableUserGradient(Fl_Widget* o, void* v);
	static void cb_user_edge_upload(Fl_Menu_* o, void* v);
	static void cb_user_gradient_upload(Fl_Menu_* o, void* v);
	static void cb_user_alpha_upload(Fl_Widget* o, void* v);

	static void cb_enableEdgeClipping(Fl_Widget* o, void* v);
	static void cb_edgeThresholdSlides(Fl_Widget* o, void* v);
	static void cb_detectEdge(Fl_Widget* o, void* v);
	
	static void cb_convDialog(Fl_Menu_* o, void* v);
	static void cb_input_kernel(Fl_Widget* o, void* v);
	static void cb_enable_normalized_kernel(Fl_Widget* o, void* v);
	static void cb_kernel_apply(Fl_Widget* o, void* v);
	static void cb_brushRGBchooser(Fl_Widget* o, void* v);

	static void cb_paintlyDialog(Fl_Menu_* o, void* v);
	

};

#endif
