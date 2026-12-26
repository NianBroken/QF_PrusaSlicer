#ifndef slic3r_GUI_AboutDialog_hpp_
#define slic3r_GUI_AboutDialog_hpp_

#include <wx/wx.h>
#include <wx/intl.h>

#include "GUI_Utils.hpp"
#include "wxExtensions.hpp"

namespace Slic3r { 
namespace GUI {

class AboutDialogLogo : public wxPanel
{
public:
    AboutDialogLogo(wxWindow* parent);
    
private:
    wxBitmap logo;
    void onRepaint(wxEvent &event);
};



class OwnershipDialog : public DPIDialog
{
public:
    OwnershipDialog();

protected:
    void on_dpi_changed(const wxRect& suggested_rect) override;
};

class AboutDialog : public DPIDialog
{
    ScalableBitmap  m_logo_bitmap;
    wxStaticBitmap* m_logo;
    int             m_ownership_btn_id { wxID_ANY };
    int             m_copy_version_btn_id { wxID_ANY };
public:
    AboutDialog();

protected:
    void on_dpi_changed(const wxRect &suggested_rect) override;
    
private:
    void onCloseDialog(wxEvent &);
    void onOwnershipBtn(wxEvent &);
    void onCopyToClipboard(wxEvent&);
};

} // namespace GUI
} // namespace Slic3r

#endif
