#include "filezilla.h"
#include "filezillaapp.h"
#include "xrc_helper.h"

#include <libfilezilla/local_filesys.hpp>

#include <wx/xrc/xh_bttn.h>
#include <wx/xrc/xh_chckb.h>
#include <wx/xrc/xh_dlg.h>
#include <wx/xrc/xh_panel.h>
#include <wx/xrc/xh_radbt.h>
#include <wx/xrc/xh_sizer.h>
#include <wx/xrc/xh_stbox.h>
#include <wx/xrc/xh_stlin.h>
#include <wx/xrc/xh_sttxt.h>
#include <wx/xrc/xh_hyperlink.h>
#include <wx/xrc/xh_stbmp.h>
#include "xh_text_ex.h"

#include <unordered_set>

void InitHandlers(wxXmlResource& res, bool extra)
{
	res.AddHandler(new wxSizerXmlHandler);
	res.AddHandler(new wxStaticTextXmlHandler);
	res.AddHandler(new wxButtonXmlHandler);
	res.AddHandler(new wxRadioButtonXmlHandler);
	res.AddHandler(new wxTextCtrlXmlHandlerEx);
	res.AddHandler(new wxCheckBoxXmlHandler);
	res.AddHandler(new wxStaticBoxXmlHandler);
	res.AddHandler(new wxStdDialogButtonSizerXmlHandler);
	res.AddHandler(new wxDialogXmlHandler);
	res.AddHandler(new wxPanelXmlHandler);
	res.AddHandler(new wxStaticLineXmlHandler);
	if (extra) {
		res.AddHandler(new wxHyperlinkCtrlXmlHandler);
		res.AddHandler(new wxStaticBitmapXmlHandler);
	}
}

namespace {
void LoadXrcFile(std::wstring const& file)
{
	static std::unordered_set<std::wstring> seen;

	if (seen.insert(file).second) {
		std::wstring dir = wxGetApp().GetResourceDir().GetPath() + L"xrc/";
		wxXmlResource* pResource = wxXmlResource::Get();
		pResource->LoadFile(wxString(dir + file));
	}
}
}

void InitXrc()
{
	static bool initialized = false;
	if (!initialized) {
		initialized = true;

		wxXmlResource* pResource = wxXmlResource::Get();

#ifndef __WXDEBUG__
		pResource->SetFlags(pResource->GetFlags() | wxXRC_NO_RELOADING);
#endif

		InitHandlers(*pResource);
	}

	LoadXrcFile(L"dialogs.xrc");
}
