#ifndef slic3r_FreqChangedParams_hpp_
#define slic3r_FreqChangedParams_hpp_

#include <memory>

#include "Event.hpp"

class wxButton;
class wxSizer;
class wxWindow;
class ScalableButton;

namespace Slic3r {

namespace GUI {

class ConfigOptionsGroup;

class FreqChangedParams
{
    double		    m_brim_width = 0.0;
    wxButton*       m_wiping_dialog_button { nullptr };
    wxButton*       m_full_spectrum_button { nullptr };
    wxSizer*        m_sizer {nullptr};

    std::shared_ptr<ConfigOptionsGroup> m_og_fff;
    std::shared_ptr<ConfigOptionsGroup> m_og_sla;

    std::vector<ScalableButton*>        m_empty_buttons;

public:

    FreqChangedParams(wxWindow* parent);
    ~FreqChangedParams() = default;

    wxButton*       get_wiping_dialog_button() noexcept { return m_wiping_dialog_button; }
    wxButton*       get_full_spectrum_button() noexcept { return m_full_spectrum_button; }
    wxSizer*        get_sizer() noexcept                { return m_sizer; }
    void            Show(bool is_fff) const;
    void            update_full_spectrum_visibility(int physical_extruder_count);

    ConfigOptionsGroup* get_og(bool is_fff);

    void            msw_rescale();
    void            sys_color_changed();
};

} // namespace GUI
} // namespace Slic3r

#endif
