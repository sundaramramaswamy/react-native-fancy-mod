#include "pch.h"

#include "FancyButton.h"
#include <limits>

namespace winrt::myfancymod::implementation {
void RegisterFancyButtonNativeComponent(
  winrt::Microsoft::ReactNative::IReactPackageBuilder const &packageBuilder) noexcept {
#ifdef RNW_NEW_ARCH
  myfancymodCodegen::RegisterFancyButtonNativeComponent<winrt::myfancymod::implementation::FancyButtonComponentView>(
    packageBuilder,
    [](const winrt::Microsoft::ReactNative::Composition::IReactCompositionViewComponentBuilder &builder) {
      builder.as<winrt::Microsoft::ReactNative::IReactViewComponentBuilder>().XamlSupport(true);
      // Use SetContentIslandComponentViewInitializer
      builder.SetContentIslandComponentViewInitializer(
        [](const winrt::Microsoft::ReactNative::Composition::ContentIslandComponentView &islandView) noexcept {
          auto userData = winrt::make_self<winrt::myfancymod::implementation::FancyButtonComponentView>();
          userData->InitializeContentIsland(islandView);
          islandView.UserData(*userData);
        });
      // Set up initial state with zero size
      builder.as<winrt::Microsoft::ReactNative::IReactViewComponentBuilder>().SetInitialStateDataFactory(
        [](const winrt::Microsoft::ReactNative::IComponentProps& /*props*/) noexcept {
          return winrt::make<FancyButtonStateData>(winrt::Windows::Foundation::Size{ 0, 0 });
        });

      // Register the measure function - reads from state
      builder.as<winrt::Microsoft::ReactNative::IReactViewComponentBuilder>().SetMeasureContentHandler(
        [](winrt::Microsoft::ReactNative::ShadowNode const& shadowNode,
           winrt::Microsoft::ReactNative::LayoutContext const& ,
           winrt::Microsoft::ReactNative::LayoutConstraints const&) noexcept {

          auto currentState = winrt::get_self<FancyButtonStateData>(shadowNode.StateData());

          if (currentState && currentState->desiredSize.Width > 0) {
            // Return the measured size from state
            return currentState->desiredSize;
          }

          // Return a default size if we don't have a measurement yet
          return winrt::Windows::Foundation::Size{ 100, 100 };
        });

      // Handle state updates
      builder.as<winrt::Microsoft::ReactNative::IReactViewComponentBuilder>().SetUpdateStateHandler(
        [](const winrt::Microsoft::ReactNative::ComponentView& view,
           const winrt::Microsoft::ReactNative::IComponentState& newState) {
          auto islandView = view.as<winrt::Microsoft::ReactNative::Composition::ContentIslandComponentView>();
          auto userData = islandView.UserData().as<winrt::myfancymod::implementation::FancyButtonComponentView>();
          userData->UpdateState(view, newState);
        });
    });
#endif
}

#ifdef RNW_NEW_ARCH
void FancyButtonComponentView::InitializeContentIsland(
  const winrt::Microsoft::ReactNative::Composition::ContentIslandComponentView &islandView) {
  auto button = winrt::Microsoft::UI::Xaml::Controls::Button();

  // Store button reference for CreateAutomationPeer
  m_button = button;

  // Enable keyboard accessibility
  button.IsTabStop(true);
  button.UseSystemFocusVisuals(true);

  // Additional event hookup/properties
  // Listen for size changes on the button
  button.SizeChanged([this](auto const& /*sender*/, auto const& /*args*/) {
    RefreshSize();
  });

  button.Click([this](auto const& /*sender*/, auto const& /*args*/) {
    if (auto eventEmitter = this->EventEmitter()) {
      myfancymodCodegen::FancyButton_OnFancyPress dummy{};
      eventEmitter->onFancyPress(dummy);
    }
  });

  m_island = winrt::Microsoft::UI::Xaml::XamlIsland{};
  m_island.Content(button);
  islandView.Connect(m_island.ContentIsland());
  m_islandView = winrt::make_weak(islandView);
}

void FancyButtonComponentView::UpdateProps(
  const winrt::Microsoft::ReactNative::ComponentView &view,
  const winrt::com_ptr<myfancymodCodegen::FancyButtonProps> &newProps,
  const winrt::com_ptr<myfancymodCodegen::FancyButtonProps> &oldProps) noexcept {
  BaseFancyButton::UpdateProps(view, newProps, oldProps);
  auto button = m_island.Content().as<winrt::Microsoft::UI::Xaml::Controls::Button>();
  button.Content(winrt::box_value(winrt::to_hstring(newProps->label)));
  RefreshSize();
}

// Measure button with new content and update state if needed.
void FancyButtonComponentView::RefreshSize() {
  auto button = m_island.Content().as<winrt::Microsoft::UI::Xaml::Controls::Button>();
  button.Measure(winrt::Windows::Foundation::Size{
      std::numeric_limits<float>::infinity(),
      std::numeric_limits<float>::infinity()
    });

  auto desiredSize = button.DesiredSize();

  if (m_state) {
    auto currentState = winrt::get_self<FancyButtonStateData>(m_state.Data());
    if (desiredSize != currentState->desiredSize) {
      m_state.UpdateStateWithMutation([desiredSize](winrt::Windows::Foundation::IInspectable /*data*/) {
        return winrt::make<FancyButtonStateData>(desiredSize);
      });
    }
  }
}

void FancyButtonComponentView::UpdateState(
  const winrt::Microsoft::ReactNative::ComponentView& /*view*/,
  const winrt::Microsoft::ReactNative::IComponentState& newState) noexcept {
  m_state = newState;
}

winrt::Windows::Foundation::IInspectable FancyButtonComponentView::CreateAutomationPeer(
  [[maybe_unused]] const winrt::Microsoft::ReactNative::ComponentView &view,
  const winrt::Microsoft::ReactNative::CreateAutomationPeerArgs &args) noexcept {
  // Return the button's native automation peer instead of the default ContentIsland peer
  // This fixes the "pane" announcement issue
  if (m_button) {
    return m_button.OnCreateAutomationPeer();
  }
  // Fallback to default if button not initialized yet
  return args.DefaultAutomationPeer();
}

#endif // #ifdef RNW_NEW_ARCH

} // namespace winrt::myfancymod::implementation
