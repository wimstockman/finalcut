/***********************************************************************
* fpickedit.h - Widget FPickEdit (a text field with a pick button)     *
*                                                                      *
* This file is part of the FINAL CUT widget toolkit                    *
*                                                                      *
* Copyright 2026 Wim Stockman <wim@thinkerwim.org>                     *
*                                                                      *
* FINAL CUT is free software; you can redistribute it and/or modify    *
* it under the terms of the GNU Lesser General Public License as       *
* published by the Free Software Foundation; either version 3 of       *
* the License, or (at your option) any later version.                  *
*                                                                      *
* FINAL CUT is distributed in the hope that it will be useful, but     *
* WITHOUT ANY WARRANTY; without even the implied warranty of           *
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the        *
* GNU Lesser General Public License for more details.                  *
*                                                                      *
* You should have received a copy of the GNU Lesser General Public     *
* License along with this program.  If not, see                        *
* <http://www.gnu.org/licenses/>.                                      *
***********************************************************************/

/*  Inheritance diagram
 *  ═══════════════════
 *
 * ▕▔▔▔▔▔▔▔▔▔▏ ▕▔▔▔▔▔▔▔▔▔▏
 * ▕ FVTerm  ▏ ▕ FObject ▏
 * ▕▁▁▁▁▁▁▁▁▁▏ ▕▁▁▁▁▁▁▁▁▁▏
 *      ▲           ▲
 *      │           │
 *      └─────┬─────┘
 *            │
 *       ▕▔▔▔▔▔▔▔▔▔▏
 *       ▕ FWidget ▏
 *       ▕▁▁▁▁▁▁▁▁▁▏
 *            ▲
 *            │
 *      ▕▔▔▔▔▔▔▔▔▔▔▔▔▔▏
 *      ▕ FPickEdit   ▏
 *      ▕▁▁▁▁▁▁▁▁▁▁▁▁▁▏
 */

#ifndef FPICKEDIT_H
#define FPICKEDIT_H

#if !defined (USE_FINAL_H) && !defined (COMPILE_FINAL_CUT)
  #error "Only <final/final.h> can be included directly."
#endif

#include <string>
#include <vector>

#include "final/widget/fbutton.h"
#include "final/widget/flabel.h"
#include "final/widget/flineedit.h"

namespace finalcut
{

//----------------------------------------------------------------------
// class FPickEdit
//----------------------------------------------------------------------

class FPickEdit : public FLineEdit
{
  public:
    // A choice: the value goes in the field, the label is shown in the list
    struct Choice
    {
      std::string value;
      std::string label;
    };

    // Constructor
    explicit FPickEdit (FWidget* = nullptr);

    // Destructor
    ~FPickEdit() noexcept override;

    // Accessors
    auto getClassName() const -> FString override;

    // Mutators
    void setChoices (const std::vector<Choice>&);

  protected:
    void draw() override;
    void onKeyPress (FKeyEvent*) override;
    void onMouseDown (FMouseEvent*) override;

  private:
    // Constants
    static constexpr std::size_t BUTTON_WIDTH = 4;  // " ..." at the right end

    // Methods
    void cb_pick();
    void drawPickButton();  // the field redraws its text over the button

    // Data members
    std::vector<Choice> choices{};
};


// FPickEdit inline functions
//----------------------------------------------------------------------
inline auto FPickEdit::getClassName() const -> FString
{ return "FPickEdit"; }

}  // namespace finalcut

#endif  // FPICKEDIT_H
