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


	void _custRenderFrame(ImVec2 p_min, ImVec2 p_max, ImU32 fill_col, float border_size, float rounding, ImU32 border_color)	{
		ImGuiContext& g = *GImGui;
		ImGuiWindow* window = g.CurrentWindow;
		window->DrawList->AddRectFilled(p_min, p_max, fill_col, rounding);
		if (border_size > 0.0f) {
			ImVec2 contraction(border_size / 3.5, border_size / 3.5);
			window->DrawList->AddRect(p_min + contraction, p_max - contraction, border_color, rounding, border_size);
		}
	}

	void _custRenderText(const char *pBegin, int length, const ImVec2 &avaliableRect,
		bool wrapEnabled = false, unsigned int maxLines = 0, float hAlignment = 0.0f) {

		if ((!wrapEnabled) || (maxLines == 1)) {
			ImGui::TextAligned(hAlignment, avaliableRect.x, "%s", pBegin);
			return;
		}
		
		ImGuiWindow* window = ImGui::GetCurrentWindow();
		const ImGuiContext& g = *GImGui;
		ImFont* font = g.Font;
		const float font_size = g.FontSize;

		ImVec2 textSizeEst = font->CalcTextSizeA(font_size, FLT_MAX, avaliableRect.x, pBegin, pBegin + length, NULL);
		textSizeEst.x = ImCeilFast(textSizeEst.x);
		unsigned int numLinesEst = ImRound64(textSizeEst.y / font_size);
		unsigned int lineSkipped = 0;
		if ((maxLines != 0) && (maxLines < numLinesEst)) {
			lineSkipped = numLinesEst - maxLines;
			numLinesEst = maxLines;
		}
		bool needAddEllipsis = lineSkipped > 0;
		
		const ImVec2 text_pos(window->DC.CursorPos.x, window->DC.CursorPos.y + window->DC.CurrLineTextBaseOffset);
		ImVec2 currTextPos = text_pos;
		ImVec2 textSizeAct(0, 0);
		const char *pCurLineStart = pBegin;
		for (int i = 0; i < numLinesEst; ++i) {
				
			const char* pLineEnd = (const char*)ImMemchr(pCurLineStart, '\n', pBegin + length - pCurLineStart);
			if (!pLineEnd) {
				pLineEnd = pBegin + length;
			}
			ImVec2 lineSize;
			if (i < numLinesEst - 1) {
				pLineEnd = ImFontCalcWordWrapPositionEx(font, font_size, pCurLineStart, pLineEnd, textSizeEst.x, 0);
				lineSize = ImGui::CalcTextSize(pCurLineStart, pLineEnd, false, textSizeEst.x);
				ImVec2 hAlignmentShift((avaliableRect.x - lineSize.x)*hAlignment,0);
				ImGui::RenderText(currTextPos+ hAlignmentShift, pCurLineStart, pLineEnd, false);
				textSizeAct.x = ImMax(textSizeAct.x, lineSize.x);
			}
			else {
				// Last line
				
				if (lineSkipped == 0) {
					// First check for full width
					pLineEnd = ImFontCalcWordWrapPositionEx(font, font_size, pCurLineStart, pLineEnd, textSizeEst.x, 0);
					if (pLineEnd < pBegin + length) {
						needAddEllipsis = true;
					}
				}

				float ellipsisWidth = 0.0;
				if (needAddEllipsis) {
					ImFontBaked* baked = font->GetFontBaked(font_size);
					ellipsisWidth = baked->GetCharAdvance(font->EllipsisChar);
					pLineEnd = ImFontCalcWordWrapPositionEx(font, font_size, pCurLineStart, pLineEnd, textSizeEst.x - ellipsisWidth - 1, 0);
				}

				lineSize = ImGui::CalcTextSize(pCurLineStart, pLineEnd, false, textSizeEst.x);
				ImVec2 hAlignmentShift((avaliableRect.x - lineSize.x- ellipsisWidth)*hAlignment, 0);
				ImGui::RenderText(currTextPos + hAlignmentShift, pCurLineStart, pLineEnd, false);
					
				if (needAddEllipsis) {
					font->RenderChar(window->DrawList, font_size, ImVec2(currTextPos.x + lineSize.x, currTextPos.y) + hAlignmentShift,
						ImGui::GetColorU32(ImGuiCol_Text), font->EllipsisChar);
				}

				textSizeAct.x = ImMax(textSizeAct.x, lineSize.x + ellipsisWidth);
			}
			textSizeAct.y += font_size;
			currTextPos.y += font_size;
			pCurLineStart = pLineEnd;
			if ((*pCurLineStart == ' ') || (*pCurLineStart == '\n')) { pCurLineStart++; }
			if (pCurLineStart >= pBegin + length) {
				break;
			}
		}

		if (hAlignment != 0.0) { textSizeAct.x = textSizeEst.x;  }
		ImRect bb(text_pos, text_pos + textSizeAct);
		ImGui::ItemSize(textSizeAct, 0.0f);
		ImGui::ItemAdd(bb, 0);

		if (needAddEllipsis && ImGui::IsItemHovered(ImGuiHoveredFlags_NoNavOverride | ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_ForTooltip)) {
			ImGui::PushFont(nullptr, 13);
			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.09,0.09,0.09,1.0));
			ImGui::SetTooltip("%s", pBegin);
			ImGui::PopStyleColor();
			ImGui::PopFont();
		}
			
	}

};