/***********************************************************************
* fpickedit.cpp - Widget FPickEdit (a text field with a pick button)   *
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

#include <algorithm>

#include "final/dialog/fdialog.h"
#include "final/widget/fbutton.h"
#include "final/widget/flabel.h"
#include "final/widget/flineedit.h"
#include "final/widget/flistbox.h"
#include "final/widget/fpickedit.h"

namespace finalcut
{

// fpickedit.cpp - A text field with a "..." pick button at its right end.


namespace
{

//----------------------------------------------------------------------
// The list of a PickChoiceDialog. A left click emits "choose" and a right
// click emits "cancel", after the list has handled the click. The mouse
// wheel moves the selection one row.
//----------------------------------------------------------------------
class PickChoiceList final : public finalcut::FListBox
{
  public:
    explicit PickChoiceList (finalcut::FWidget* parent) : FListBox{parent} {}

  protected:
    void onMouseDown (finalcut::FMouseEvent* ev) override
    {
      FListBox::onMouseDown (ev);

      if (ev->getButton() == finalcut::MouseButton::Left)
        emitCallback ("choose");
      else if (ev->getButton() == finalcut::MouseButton::Right)
        emitCallback ("cancel");
    }

    // Enter chooses the selected row, Escape cancels the dialog
    void onKeyPress (finalcut::FKeyEvent* ev) override
    {
      const auto key = ev->key();

      if (key == finalcut::FKey::Enter || key == finalcut::FKey::Return)
      {
        ev->accept();
        emitCallback ("choose");
        return;
      }

      if (key == finalcut::FKey::Escape)
      {
        ev->accept();
        emitCallback ("cancel");
        return;
      }

      FListBox::onKeyPress (ev);
    }

    void onWheel (finalcut::FWheelEvent* ev) override
    {
      const auto direction = ev->getWheel();
      const std::size_t count = getCount();

      if (count == 0 || (direction != finalcut::MouseWheel::Up
                      && direction != finalcut::MouseWheel::Down))
      {
        FListBox::onWheel (ev);
        return;
      }

      const std::size_t current = currentItem();  // rows are numbered from 1
      std::size_t target = current;

      if (direction == finalcut::MouseWheel::Up)
        target = (current > 1) ? current - 1 : 1;
      else
        target = std::min (current + 1, count);

      setCurrentItem (target);
      redraw();
    }
};

//----------------------------------------------------------------------
// A dialog with the choices of a FPickEdit. value() is the chosen value.
//----------------------------------------------------------------------
class PickChoiceDialog final : public finalcut::FDialog
{
  public:
    PickChoiceDialog (finalcut::FWidget* parent, const std::string& title,
                      const std::vector<FPickEdit::Choice>& choices,
                      const std::string& current)
      : FDialog{finalcut::FString{title.c_str()}, parent}
      , choices_{choices}
    {
      setModal();

      for (const auto& choice : choices_)
        list.insert (finalcut::FString{choice.label.c_str()});

      // The rows of a FListBox are numbered from 1
      for (std::size_t i = 0; i < choices_.size(); ++i)
      {
        if (choices_[i].value == current)
        {
          list.setCurrentItem (i + 1);
          break;
        }
      }

      btnOk.addCallback ("clicked", this, &PickChoiceDialog::cb_ok);
      btnCancel.addCallback ("clicked", this, &PickChoiceDialog::cb_cancel);
      list.addCallback ("choose", this, &PickChoiceDialog::cb_ok);
      list.addCallback ("cancel", this, &PickChoiceDialog::cb_cancel);
    }

    std::string value() const { return chosen; }

  private:
    void initLayout() override
    {
      FDialog::initLayout();
      // in the middle of the screen, as the date dialog: the position of a
      // window is absolute (the root widget gives the screen size)
      int max_width = 80;   // fallback to xterm default size
      int max_height = 24;
      const auto& root_widget = getRootWidget();

      if ( root_widget )
      {
        max_width = int(root_widget->getClientWidth());
        max_height = int(root_widget->getClientHeight());
      }

      const int x = 1 + (max_width - 40) / 2;
      const int y = 1 + (max_height - 16) / 3;
      setGeometry ( finalcut::FPoint{x, y}, finalcut::FSize{40, 16} );
      list.setGeometry (finalcut::FPoint{2, 2}, finalcut::FSize{36, 10});
      btnOk.setGeometry (finalcut::FPoint{8, 13}, finalcut::FSize{10, 1});
      btnCancel.setGeometry (finalcut::FPoint{22, 13}, finalcut::FSize{10, 1});
      list.setFocus();  // the list gets the keyboard and the mouse first
    }

    void cb_ok()
    {
      const std::size_t row = list.currentItem();  // 1-based

      if (row >= 1 && row <= choices_.size())
        chosen = choices_[row - 1].value;

      done (ResultCode::Accept);
    }

    void cb_cancel() { done (ResultCode::Reject); }

    std::vector<FPickEdit::Choice> choices_;
    std::string chosen{};
    PickChoiceList list{this};
    finalcut::FButton btnOk{"&OK", this};
    finalcut::FButton btnCancel{"&Cancel", this};
};

}  // namespace

//----------------------------------------------------------------------
FPickEdit::FPickEdit (finalcut::FWidget* parent)
  : finalcut::FLineEdit{parent}
{
  // The field is one widget: its shadow, label, text and "activate" signal
  // come from FLineEdit
}

//----------------------------------------------------------------------
FPickEdit::~FPickEdit() noexcept = default;

//----------------------------------------------------------------------
void FPickEdit::setChoices (const std::vector<Choice>& new_choices)
{
  choices = new_choices;
}

//----------------------------------------------------------------------
void FPickEdit::draw()
{
  finalcut::FLineEdit::draw();
  drawPickButton();
}

//----------------------------------------------------------------------
void FPickEdit::drawPickButton()
{
  // the pick button: " ..." at the right end of the field
  const int x = int(getWidth()) - int(BUTTON_WIDTH) + 1;
  print() << FPoint{x, 1} << FString{" ..."};
}

//----------------------------------------------------------------------
void FPickEdit::onKeyPress (finalcut::FKeyEvent* ev)
{
  // Enter opens the choices (when there are some); other keys go to the field
  if ( !ev->isAccepted() && !choices.empty()
       && (ev->key() == finalcut::FKey::Enter || ev->key() == finalcut::FKey::Return) )
  {
    ev->accept();
    cb_pick();
    return;
  }
  finalcut::FLineEdit::onKeyPress (ev);
  drawPickButton();  // a key press redraws the text over the button
}

//----------------------------------------------------------------------
void FPickEdit::onMouseDown (finalcut::FMouseEvent* ev)
{
  // a click on the pick button chooses a value; elsewhere the text field
  // handles the click
  if (ev->getX() >= int(getWidth()) - int(BUTTON_WIDTH))
  {
    cb_pick();
    return;
  }
  finalcut::FLineEdit::onMouseDown (ev);
  drawPickButton();
}

//----------------------------------------------------------------------
void FPickEdit::cb_pick()
{
  if (choices.empty())
  {
    // No choices: the user of the widget handles the pick
    emitCallback ("pick");
    return;
  }

  auto* dialog = new PickChoiceDialog{ getParentWidget(), "Choose a value"
                                     , choices, getText().toString() };
  const bool accepted = dialog->exec() == finalcut::FDialog::ResultCode::Accept;
  const std::string value = dialog->value();
  delete dialog;

  if (accepted)
  {
    setText (finalcut::FString{value.c_str()});
    drawPickButton();
    emitCallback ("changed");
  }
}

}  // namespace finalcut
