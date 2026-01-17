#pragma once

#include "pch.h"

#ifdef RNW_NEW_ARCH

#include "codegen/react/components/RNMyfancymodSpec/FancyButton.g.h"

#include <winrt/Microsoft.ReactNative.h>
#include <winrt/Microsoft.ReactNative.Composition.h>
#include <winrt/Microsoft.ReactNative.Composition.Experimental.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.h>

#endif

namespace winrt::myfancymod::implementation {

void RegisterFancyButtonNativeComponent(
  winrt::Microsoft::ReactNative::IReactPackageBuilder const &packageBuilder) noexcept;

#ifdef RNW_NEW_ARCH

// State to store the measured size
struct FancyButtonStateData : winrt::implements<FancyButtonStateData, winrt::IInspectable> {
  FancyButtonStateData(winrt::Windows::Foundation::Size ds) : desiredSize(ds) {}
  winrt::Windows::Foundation::Size desiredSize;
};

struct FancyButtonComponentView : winrt::implements<FancyButtonComponentView, winrt::IInspectable>,
                                  myfancymodCodegen::BaseFancyButton<FancyButtonComponentView> {
  void InitializeContentIsland(
    const winrt::Microsoft::ReactNative::Composition::ContentIslandComponentView &islandView);

  void UpdateProps(
    const winrt::Microsoft::ReactNative::ComponentView &/*view*/,
    const winrt::com_ptr<myfancymodCodegen::FancyButtonProps> &newProps,
    const winrt::com_ptr<myfancymodCodegen::FancyButtonProps> &oldProps) noexcept override;

  void UpdateState(
    const winrt::Microsoft::ReactNative::ComponentView &/*view*/,
    const winrt::Microsoft::ReactNative::IComponentState &newState) noexcept override;

  // Override CreateAutomationPeer to use button's native automation peer
  winrt::Windows::Foundation::IInspectable CreateAutomationPeer(
    const winrt::Microsoft::ReactNative::ComponentView &view,
    const winrt::Microsoft::ReactNative::CreateAutomationPeerArgs &args) noexcept override;

  // Make button public so CreateAutomationPeer can access it
  winrt::Microsoft::UI::Xaml::Controls::Button m_button{ nullptr };

private:
  void RefreshSize();

  winrt::weak_ref<winrt::Microsoft::ReactNative::Composition::ContentIslandComponentView> m_islandView;
  winrt::Microsoft::UI::Xaml::XamlIsland m_island{nullptr};
  winrt::Microsoft::ReactNative::IComponentState m_state{ nullptr };
};

#endif // #ifdef RNW_NEW_ARCH

} // namespace winrt::myfancymod::implementation
