#include "TUI.hpp"

TUI::TUI()
{
  using namespace ftxui;

  Component input_name = Input(&name, "name");
  InputOption password_option;
  password_option.password = true;
  Component input_password = Input(&password, "password", password_option);
  // The component tree:
  auto component = Container::Vertical({
      input_name,
      input_password,
  });

  // Tweak how the component tree is rendered:
  auto renderer = Renderer(component, [&] {
    return vbox({
               hbox(text(" First name : "), input_name->Render()),
               hbox(text(" Password   : "), input_password->Render())
           }) |
           border;
  });

  auto screen = ScreenInteractive::TerminalOutput();
  screen.Loop(renderer);
}

void startTUI()
{
    
}