#include "IGBoost.h"

using namespace std;

namespace IGBoost {

	int RBaseObject::_acting_id_base = 13579;

	ImVec2 stdSizeEstimator(const ImVec2 &avaliableRect = ImVec2(-1, -1)) {
		static ImGuiContext*  g = ImGui::GetCurrentContext();
		static ImGuiWindow* w = g->CurrentWindow;
		float avw = g->NextItemData.HasFlags & ImGuiNextItemDataFlags_HasWidth ? g->NextItemData.Width : w->DC.ItemWidth;
		return ImVec2(avw, -1);
	}

	ImVec2 stdSizeUnknown(const ImVec2 &) {
		return ImVec2(-1, -1);
	}
	function<ImVec2(const ImVec2&)> constSizeEstimator(float w, float h) {
		return constSizeEstimator(ImVec2(w, h));
	}
	function<ImVec2(const ImVec2&)> constSizeEstimator(const ImVec2 &constSize) {
		return [constSize](const ImVec2&) -> ImVec2 { return constSize; };
	}

	function<void(const ImVec2&)> RSpacingFunc = [](const ImVec2&) {  ImGui::Spacing(); };
};