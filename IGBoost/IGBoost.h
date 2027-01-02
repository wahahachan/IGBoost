#pragma once

#ifndef IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE_MATH_OPERATORS
#endif

#include "imgui.h"
#include "imgui_internal.h"

#include <vector>
#include <functional>
#include <algorithm>
#include <future>
#include <any>
#include <optional>
#include <string>

namespace IGBoost {

	using namespace std;

	ImVec2 stdSizeEstimator(const ImVec2&);
	ImVec2 stdSizeUnknown(const ImVec2&);
	function<ImVec2(const ImVec2&)> constSizeEstimator(float w, float h);
	function<ImVec2(const ImVec2&)> constSizeEstimator(const ImVec2&);

	enum ElementScaleSpecial {
		ElementScaleUnknown = -1,
		ElementScaleFit = -2,
		ElementScaleExtend = -3,
	};

	enum class Anchor : int {
		TopLeft = 1,
		TopRight,
		BottomLeft,
		BottomRight,
	};

	enum class HorizontalAlignment : int {
		Left = 1,
		Center,
		Right,
	};

	enum class VerticalAlignment : int {
		Top = 1,
		Center,
		Bottom,
	};

	class ImVec4b : public ImVec4 {
	public:
		ImVec4b(float four_sides) : ImVec4(four_sides, four_sides, four_sides, four_sides) {}
		ImVec4b(float top_bottom, float right_left) : ImVec4(top_bottom, right_left, top_bottom, right_left) {}
		ImVec4b(float top, float right_left, float bottom) : ImVec4(top, right_left, bottom, right_left) {}
		ImVec4b(float top, float right, float bottom, float left) : ImVec4(top, right, bottom, left) {}

		inline float top() const { return x; }
		inline float right() const { return y; }
		inline float bottom() const { return z; }
		inline float left() const { return w; }
	};

	struct TextDecorator {
		std::optional<ImVec4> color;
		std::optional<ImVec4> disabledColor;
		HorizontalAlignment hAlign = HorizontalAlignment::Left;
		VerticalAlignment vBaselineAlign = VerticalAlignment::Top;
		bool disabled = false;
		bool wrapEnabled = false;
		unsigned int wrapMaxNumLine = 0;		// 0 represent no limit

		TextDecorator& setColor(std::optional<ImVec4> _color = nullopt,
			std::optional<ImVec4> _disabledColor = nullopt) {
			color = _color;
			disabledColor = _disabledColor;
			return *this;
		}
		TextDecorator& setHorizontalAlignment(HorizontalAlignment _hAlign = HorizontalAlignment::Left) {
			hAlign = _hAlign;
			return *this;
		}
		TextDecorator& setBaselineVerticalAlignment(VerticalAlignment _vBaselineAlign = VerticalAlignment::Top) {
			vBaselineAlign = _vBaselineAlign;
			return *this;
		}
		TextDecorator& setDisabled(bool _disabled = true) {
			disabled = _disabled;
			return *this;
		}
		TextDecorator& setWrapEnabled(bool _wrapEnabled = true, unsigned int _wrapMaxNumLine = 0) {
			wrapEnabled = _wrapEnabled;
			wrapMaxNumLine = _wrapMaxNumLine;
			return *this;
		}
	};

	struct RectDecorator {
		std::optional<ImU32> bgColor;
		float borderSize = 0.0f;
		std::optional<ImU32> borderColor;
		float rounding = 0.0f;
		ImVec4b margin = 0.0f;			// top right btm left
		ImVec4b padding = 0.0f;
		
		bool dropShadow = false;
		ImVec4 shadowColor = { 70, 70, 70, 45 };
		float shadowAngle = 310.f;
		float diffuseRadius = 2.0f;
		float shadowStrength = 7.0f;

		RectDecorator& setBgColor(ImU32 background_color) {
			bgColor = background_color;
			return *this;
		}

		RectDecorator& setBorderSize(float border_size) {
			borderSize = border_size;
			return *this;
		}

		RectDecorator& setBorderColor(ImU32 border_color) {
			borderColor = border_color;
			return *this;
		}

		RectDecorator& setRounding(float _rounding) {
			rounding = _rounding;
			return *this;
		}

		RectDecorator& setMargin(float four_sides) {
			margin.w = margin.x = margin.y = margin.z = four_sides;
			return *this;
		}
		RectDecorator& setMargin(float top_bottom, float right_left) {
			margin.x = margin.z = top_bottom;
			margin.w = margin.y = right_left;
			return *this;
		}
		RectDecorator& setMargin(float top, float right_left, float bottom) {
			margin.x = top;
			margin.y = margin.w = right_left;
			margin.z = bottom;
			return *this;
		}
		RectDecorator& setMargin(float top, float right, float bottom, float left) {
			margin.x = top;
			margin.y = right;
			margin.z = bottom;
			margin.w = left;
			return *this;
		}
		RectDecorator& setPadding(float four_sides) {
			padding.w = padding.x = padding.y = padding.z = four_sides;
			return *this;
		}
		RectDecorator& setPadding(float top_bottom, float right_left) {
			padding.x = padding.z = top_bottom;
			padding.w = padding.y = right_left;
			return *this;
		}
		RectDecorator& setPadding(float top, float right_left, float bottom) {
			padding.x = top;
			padding.y = padding.w = right_left;
			padding.z = bottom;
			return *this;
		}
		RectDecorator& setPadding(float top, float right, float bottom, float left) {
			padding.x = top;
			padding.y = right;
			padding.z = bottom;
			padding.w = left;
			return *this;
		}

		RectDecorator& enableShadow(bool enable = true) {
			dropShadow = enable;
			return *this;
		}

		RectDecorator& setShadow(std::optional<ImVec4> shadow_color = nullopt,
			std::optional<float> shadow_angle = nullopt,
			std::optional<float> diffuse_radius = nullopt, std::optional<float> shadow_strength = nullopt) {
			
			if (shadow_color.has_value()) {
				shadowColor = shadow_color.value();
			}
			if (shadow_angle.has_value()) {
				shadowAngle = ImClamp(shadow_angle.value(), 0.0f, 359.999f);
			}
			if (diffuse_radius.has_value()) {
				diffuseRadius = ImClamp(diffuse_radius.value(), 0.0f, 5.0f);
			}
			if (shadow_strength.has_value()) {
				shadowStrength = ImClamp(shadow_strength.value(), 1.0f, 10.0f);
			}
			return *this;
		}

		
	};

	const float FIT_ELEMENT_UNKNOWN_SIZE_FALLBACK = 10.0;

	//function<void(const ImVec2&)> RSpacingFunc = [](const ImVec2&) {  ImGui::Spacing(); };

	class RBaseObject {
	public:
		RBaseObject() = default;
		virtual ~RBaseObject() {}
		virtual inline ImVec2 estimateSize(const ImVec2 &avaliableRect) const = 0;
		virtual void render(const ImVec2 &rect) = 0;
		virtual RBaseObject* make() const & = 0;
		virtual RBaseObject* make() && = 0;
		virtual void release() = 0;

		static int _acting_id_base;
	};

	template <typename T>
	class RObject : public RBaseObject {
	protected:
		int _acting_id;
	public:
		RObject() : _acting_id(RBaseObject::_acting_id_base++) {}
		virtual ~RObject() {}

		virtual inline ImVec2 estimateSize(const ImVec2 &avaliableRect = ImVec2(-1, -1)) const override {
			return ImVec2(-1, -1);
		}

		virtual RBaseObject* make() const & override {
			return new T(static_cast<const T&>(*this));
		}

		virtual RBaseObject* make() && override {
			return new T(std::move(static_cast<const T&>(*this)));
		}

		virtual void release() override {}
	};

	class BlankElement : public RObject<BlankElement> {
		friend class RObject<BlankElement>;
	public:
		using RObject::RObject;
		static RBaseObject* create() {
			return new BlankElement();
		}
		virtual inline ImVec2 estimateSize(const ImVec2 &avaliableRect = ImVec2(-1, -1)) const override {
			return ImVec2(0, 0);
		}
		virtual void render(const ImVec2 &rect) override {
			ImGui::Spacing();
		}
	};

	class SingleElement : public RObject<SingleElement> {
		friend class RObject<SingleElement>;
		function<void(const ImVec2&)> _rf;
		function<ImVec2(const ImVec2&)> _sizeEst;
	public:
		SingleElement(function<void(const ImVec2&)> rf, function<ImVec2(const ImVec2&)> sizeEst = stdSizeEstimator) :
			_rf(rf), _sizeEst(sizeEst) {}

		virtual inline ImVec2 estimateSize(const ImVec2 &avaliableRect = ImVec2(-1, -1)) const override {
			return _sizeEst(avaliableRect);
		}
		virtual void render(const ImVec2 &rect) override {
			_rf(rect);
		}
	};

	class FloatingElement : public RObject<FloatingElement> {
		friend class RObject<FloatingElement>;
		RBaseObject *_child;
		Anchor _anchor;
		ImVec2 _position;

		FloatingElement(const FloatingElement&) = default;
	public:
		FloatingElement() = default;
		FloatingElement(RBaseObject *child,
			Anchor anchor = Anchor::TopLeft, const ImVec2 &position = ImVec2(0, 0))
		: _child(child), _anchor(anchor), _position(position) {}
		
		FloatingElement(FloatingElement &&src) noexcept {
			_child = src._child;
			src._child = nullptr;
			_anchor = src._anchor;
			_position = src._position;
		};
		
		FloatingElement& operator=(FloatingElement &&src) noexcept {
			_child = src._child;
			src._child = nullptr;
			_anchor = src._anchor;
			_position = src._position;
			return *this;
		}

		virtual ~FloatingElement() {
			release();
		}

		virtual void release() override {
			if (_child) {
				delete _child;
				_child = nullptr;
			}			
		}

		virtual inline ImVec2 estimateSize(const ImVec2 &avaliableRect = ImVec2(-1, -1)) const override {
			return _child->estimateSize(avaliableRect);
		}

		virtual void render(const ImVec2 &avaliableRect = ImVec2(-1, -1)) override {
			ImGuiWindow* curWindow = ImGui::GetCurrentWindow();
			float topOffset = curWindow->TitleBarHeight + curWindow->MenuBarHeight;
			ImVec2 childSize = _child->estimateSize(avaliableRect);
			ImVec2 newCursorPos(0, 0);
			if ((_anchor == Anchor::TopLeft) || (_anchor == Anchor::TopRight)) {
				newCursorPos.y = _position.y + topOffset + curWindow->Scroll.y;
			}
			else {
				newCursorPos.y = curWindow->SizeFull.y 
					- curWindow->ScrollbarSizes.y
					+ curWindow->Scroll.y
					- childSize.y + _position.y;
			}

			if ((_anchor == Anchor::TopLeft) || (_anchor == Anchor::BottomLeft)) {
				newCursorPos.x = _position.x + curWindow->Scroll.x;
			}
			else {
				newCursorPos.x = curWindow->SizeFull.x 
					- curWindow->ScrollbarSizes.x
					+ curWindow->Scroll.x
					- childSize.x + _position.x;
			}

			ImVec2 oriPos = ImGui::GetCursorPos();
			ImGui::SetCursorPos(newCursorPos);
			ImGui::SetNextItemAllowOverlap();
			_child->render(avaliableRect);
			ImGui::SetCursorPos(oriPos);
			ImGui::Dummy(ImVec2(0,0));		// <-- I have no idea why this is needed
		}
	
	};

	void _custRenderText(const char *pBegin, int length, const ImVec2 &avaliableRect,
		bool wrapEnabled , unsigned int maxLines , float hAlignment );

	class Text : public RObject<Text> {
		friend class RObject<Text>;
		string _label;
		ImFont* _font;
		float _font_size_base;
		TextDecorator _textDecorator;

	public:
		Text() = default;
		Text(string label, ImFont *font = nullptr, float font_size_base = 0.0,
			TextDecorator textDecorator = TextDecorator()) : _label(label),
			_font(font), _font_size_base(font_size_base), _textDecorator(textDecorator)
		{}
		virtual ~Text() = default;

		virtual inline ImVec2 estimateSize(const ImVec2 &avaliableRect = ImVec2(-1, -1)) const override {
			// This function returns basic rendered size, excluding vBaselineAlign as this subjects
			// to other elements in the same line
			
			if ((_textDecorator.wrapEnabled) && (avaliableRect.x == -1)) {
				IM_ASSERT_USER_ERROR(0, "Cannot estimate the size of wrapped text without a boundary.");
				return ImVec2(-1, -1);
			}

			ImVec2 s(0, 0);
			if ((!_textDecorator.wrapEnabled) || (_textDecorator.wrapMaxNumLine == 1)) {
				const ImGuiContext& g = *GImGui;
				ImGuiWindow* window = g.CurrentWindow;
				float fSize = _font_size_base > 0.0 ? _font_size_base : g.FontSizeBase;
				fSize *= g.Style.FontScaleMain;
				fSize *= g.Style.FontScaleDpi;

				if (window != NULL)
					fSize *= window->FontWindowScale;

				s.y = fSize;
			}
			else {
				ImGui::PushFont(_font, _font_size_base);
				ImGuiWindow* window = ImGui::GetCurrentWindow();
				const ImGuiContext& g = *GImGui;
				ImFont* font = g.Font;
				const float fSize = g.FontSize;
				
				ImVec2 textSizeEst = font->CalcTextSizeA(fSize, FLT_MAX, avaliableRect.x, _label.c_str(), _label.c_str() + _label.length(), NULL);
				textSizeEst.x = ImCeilFast(textSizeEst.x);
				unsigned int numLinesEst = ImRound64(textSizeEst.y / fSize);

				if ((_textDecorator.wrapMaxNumLine != 0) && (_textDecorator.wrapMaxNumLine < numLinesEst)) {
					numLinesEst = _textDecorator.wrapMaxNumLine;
				}
				ImGui::PopFont();
				s.y = numLinesEst *fSize;
				s.x = textSizeEst.x;
			}

			if (_textDecorator.hAlign != HorizontalAlignment::Left) {
				s.x = avaliableRect.x;
			}
			return s;
		}
		virtual void render(const ImVec2 &avaliableRect = ImVec2(-1, -1)) override {
			ImGuiWindow* window = ImGui::GetCurrentWindow();
			const ImGuiContext& g = *GImGui;
			ImGui::PushFont(_font, _font_size_base);
			std::optional<ImVec4> tmpColor = _textDecorator.color;
			if (_textDecorator.disabled) {
				tmpColor = _textDecorator.disabledColor.value_or(g.Style.Colors[ImGuiCol_TextDisabled]);
			}
			if (tmpColor.has_value()) {
				ImGui::PushStyleColor(ImGuiCol_Text, tmpColor.value());
			}
			
			float halignment = 0.0;
			switch (_textDecorator.hAlign) {
			case HorizontalAlignment::Center:
				halignment = 0.5f;
				break;
			case HorizontalAlignment::Right:
				halignment = 1.0f;
				break;
			default:
				break;
			}
			
			
			if (_textDecorator.vBaselineAlign == VerticalAlignment::Center) {
				float tmpHeight = _textDecorator.wrapEnabled ? estimateSize(avaliableRect).y : g.FontSize;
				window->DC.CurrLineSize.y = ImMax(window->DC.CurrLineSize.y, g.FontSize);
				window->DC.CurrLineTextBaseOffset = ImMax(window->DC.CurrLineTextBaseOffset, (window->DC.CurrLineSize.y - tmpHeight) / 2);
			}
			
			else if (_textDecorator.vBaselineAlign == VerticalAlignment::Bottom) {
				float tmpHeight = _textDecorator.wrapEnabled ? estimateSize(avaliableRect).y : g.FontSize;
				window->DC.CurrLineSize.y = ImMax(window->DC.CurrLineSize.y, g.FontSize);
				window->DC.CurrLineTextBaseOffset = ImMax(window->DC.CurrLineTextBaseOffset, (window->DC.CurrLineSize.y - tmpHeight));
			}
			else {
				window->DC.CurrLineSize.y = ImMax(window->DC.CurrLineSize.y, g.FontSize);
			}
			
			if (_textDecorator.wrapEnabled) {
				_custRenderText(_label.c_str(), _label.length(), avaliableRect, true, _textDecorator.wrapMaxNumLine , halignment);
			}
			else {
				ImGui::TextAligned(halignment, avaliableRect.x, "%s", _label.c_str());
			}
			//ImGui::Text("%s", _label.c_str());
			if (tmpColor.has_value()) {
				ImGui::PopStyleColor();
			}
			ImGui::PopFont();
		}

		virtual Text& updateLabel(const char *fmt, ...) {
			va_list args;
			va_start(args, fmt);
			va_list dup; 
			va_copy(dup, args);
			int size_s = std::vsnprintf(nullptr, 0, fmt, args);
			va_end(args);
			_label.resize(size_s);
			std::vsnprintf(const_cast<char *>(_label.c_str()), size_s+1, fmt, dup);
			va_end(dup);
			return *this;
		}
		
		TextDecorator& textDecorator() {
			return _textDecorator;
		}

	};

	void _custRenderFrame(ImVec2 p_min, ImVec2 p_max, ImU32 fill_col, float border_size = 0.0f, float rounding = 0.0f, ImU32 border_color = 0);

	class Rectangle : public RObject<Rectangle> {
		friend class RObject<Rectangle>;
		ImVec2 _size;
		RectDecorator _rectDecorator;
		RBaseObject *_child;
		HorizontalAlignment _childHAlign;
		VerticalAlignment _childVAlign;
		
		Rectangle(const Rectangle&) = default;
	public:
		Rectangle() = default;
		Rectangle(ImVec2 size, const RectDecorator &rectDecorator = RectDecorator(),
			RBaseObject *child = nullptr,
			HorizontalAlignment childHorizonalAlignment = HorizontalAlignment::Left,  
			VerticalAlignment childVerticalAlignment = VerticalAlignment::Top) :  
			_size(size), _rectDecorator(rectDecorator),
			_child(child), _childHAlign(childHorizonalAlignment), 
			_childVAlign(childVerticalAlignment)
		{
		}
		
		virtual ~Rectangle() {
			release();
		}

		virtual void release() override {
			if (_child) {
				delete _child;
				_child = nullptr;
			}
		}

		virtual inline ImVec2 estimateSize(const ImVec2 &avaliableRect = ImVec2(-1, -1)) const override {
			return _size;
		}

		virtual void render(const ImVec2 &avaliableRect = ImVec2(-1, -1)) override {
			ImGuiWindow* window = ImGui::GetCurrentWindow();
			if (window->SkipItems)
				return;
			const ImGuiContext& g = *GImGui;
			const ImGuiStyle& style = g.Style;

			const ImU32 borderColor = _rectDecorator.borderSize > 0 ?
				_rectDecorator.borderColor.value_or(ImGui::GetColorU32(ImGuiCol_Border)) : 0;

			ImVec2 pos = window->DC.CursorPos + ImVec2(_rectDecorator.margin.left(), _rectDecorator.margin.top());
			ImVec2 posEnd = pos + _size
				- ImVec2(_rectDecorator.margin.right() + _rectDecorator.margin.left(),
					_rectDecorator.margin.top() + _rectDecorator.margin.bottom());
			
			if (_rectDecorator.dropShadow) {
				ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0);
				ImVec2 step_dir(ImCos(_rectDecorator.shadowAngle/180.0 * IM_PI), 
					-ImSin(_rectDecorator.shadowAngle / 180.0 * IM_PI));
				float fullrange = ImClamp(_rectDecorator.diffuseRadius, + 0.7f, 5.0f) * 2.2;
				ImVec2 zzkS = pos, zzkE = posEnd;
				zzkS += step_dir * fullrange;
				zzkE += step_dir * fullrange;
				float shadowAlpha = ImMin(_rectDecorator.shadowColor.w, 15.0f)*0.65
					+ ImMin(_rectDecorator.shadowStrength, 10.0f) * 0.75 - _rectDecorator.diffuseRadius*0.26;
				for (int i = 0; i < 5; ++i) {
					ImGui::RenderFrame(zzkS, zzkE, 
						IM_COL32(_rectDecorator.shadowColor.x, _rectDecorator.shadowColor.y, _rectDecorator.shadowColor.z, 
							shadowAlpha + i * 2.65), true, _rectDecorator.rounding);
					zzkS -= step_dir * fullrange * 0.22;
					zzkE -= step_dir * fullrange * 0.22;
				}
				ImGui::PopStyleVar(1);
			}

			ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, _rectDecorator.borderSize);
			IGBoost::_custRenderFrame(pos, posEnd, _rectDecorator.bgColor.value_or(ImGui::GetColorU32(ImGuiCol_DragDropTargetBg)), _rectDecorator.borderSize, _rectDecorator.rounding, borderColor);

			ImGui::PopStyleVar(1);
			if (_child) {
				ImGuiWindowTempData pushedDC;
				memcpy(&pushedDC, &window->DC, sizeof(ImGuiWindowTempData));
				window->DC.CurrLineSize = window->DC.PrevLineSize = ImVec2(0.0f, 0.0f);
				window->DC.CurrLineTextBaseOffset = window->DC.PrevLineTextBaseOffset = 0.0f;
				window->DC.IsSameLine = window->DC.IsSetPos = false;
				window->DC.CursorPos += ImVec2(_rectDecorator.margin.left() + _rectDecorator.padding.left(),
					_rectDecorator.margin.top() + _rectDecorator.padding.top());

				float pushedWindowPosX = window->Pos.x;
				// window->Pos.x shift to pre-counter "ItemSize()" weird calculation
				window->Pos.x = IM_TRUNC(window->DC.CursorPos.x - window->DC.Indent.x - window->DC.ColumnsOffset.x);

				ImVec2 clipStart = window->DC.CursorPos;
				ImVec2 clipEnd = posEnd - ImVec2(_rectDecorator.padding.right(), _rectDecorator.padding.bottom());

				ImVec2 childSize = _child->estimateSize(avaliableRect);
				ImVec2 childPosShift = ImVec2(0, 0);
				ImVec2 bb = clipEnd - clipStart;
				if (_childHAlign == HorizontalAlignment::Center) {
					if (childSize.x >= 0.0f) {
						childPosShift.x = ImTrunc( ImMax(bb.x - childSize.x, 0.0f) / 2.0);
					}
				}
				else if (_childHAlign == HorizontalAlignment::Right) {
					if (childSize.x >= 0.0f) {
						childPosShift.x = ImMax(bb.x - childSize.x, 0.0f);
					}
				}
				if (_childVAlign == VerticalAlignment::Center) {
					if (childSize.y >= 0.0f) {
						childPosShift.y = ImTrunc( ImMax(bb.y - childSize.y, 0.0f) / 2.0);
					}
				}
				else if (_childVAlign == VerticalAlignment::Bottom) {
					if (childSize.y >= 0.0f) {
						childPosShift.y = ImMax(bb.y - childSize.y, 0.0f);
					}
				}
				
				ImGui::PushClipRect(clipStart, clipEnd, true);
				ImGui::PushID(_acting_id);
				window->DC.CursorPos += childPosShift;
				window->Pos.x += childPosShift.x;

				_child->render(bb);
				
				ImGui::PopID();
				ImGui::PopClipRect();
			
				window->Pos.x = pushedWindowPosX;
				memcpy(&window->DC, &pushedDC, sizeof(ImGuiWindowTempData));
			}
			
			ImGui::ItemAdd(ImRect(pos, posEnd), _acting_id);
			ImGui::ItemSize(_size);
		}

		RectDecorator& rectDecorator() {
			return _rectDecorator;
		}
	};


	class HorizontalLayouter : public RObject<HorizontalLayouter> {
		friend class RObject<HorizontalLayouter>;
		vector<RBaseObject*> _children;
		vector<float> _dist;

		HorizontalLayouter(const HorizontalLayouter&) = default;

	public:
		HorizontalLayouter() : HorizontalLayouter({}, {}) {}
		HorizontalLayouter(vector<RBaseObject*> children, vector<float> dist = {}) :
			_children(children), _dist(dist) {
			if (_dist.size() < _children.size()) {
				std::fill_n(std::back_inserter(_dist), _children.size() - _dist.size(), 1.0f);
			}
		}

		virtual ~HorizontalLayouter() {
			release();
		}

		HorizontalLayouter(HorizontalLayouter &&src) noexcept {
			_children = std::move(src._children);
			_dist = std::move(src._dist);
		};

		HorizontalLayouter& operator=(HorizontalLayouter &&src) noexcept {
			_children = std::move(src._children);
			_dist = std::move(src._dist);
			return *this;
		}

		virtual void release() override {
			for (auto c : _children) {
				delete c;
			}
			_children.clear();
			_dist.clear();
		}

		virtual inline ImVec2 estimateSize(const ImVec2 &avaliableRect = ImVec2(-1, -1)) const override {
			float fitReqWidth = 0.0;
			float maxHeight = ElementScaleUnknown; // maxHeight init as -1
			bool hasFit = false, hasUnknown = false, hasExtend = false;
			for (unsigned int i = 0; i < _dist.size(); i++) {
				ImVec2 tempSize = _children[i]->estimateSize(avaliableRect);
				if (_dist[i] >= 0) {
					// by scale
					hasUnknown = true;
				}
				else if (_dist[i] == ElementScaleUnknown) {
					// this should not happen
					IM_ASSERT_USER_ERROR(0, "ElementScaleUnknown cannot be used in distribution policy.");
					//hasUnknown = true;
				}
				else if (_dist[i] == ElementScaleFit) {
					hasFit = true;
					if (tempSize.x < 0) {
						fitReqWidth += FIT_ELEMENT_UNKNOWN_SIZE_FALLBACK;
					}
					else {
						fitReqWidth += tempSize.x;
					}
				}
				else if (_dist[i] == ElementScaleExtend) {
					hasExtend = true;
				}
				if (tempSize.y >= 0.0) {
					maxHeight == max(tempSize.y, maxHeight);
				}
			}
			if (hasExtend) {
				if (avaliableRect.x >= 0) {
					return ImVec2(avaliableRect.x, maxHeight);
				}
				return ImVec2(ElementScaleExtend, maxHeight);
			}
			if ((hasFit) && (!hasUnknown)) { return ImVec2(fitReqWidth, maxHeight); }
			
			// if ((hasFit) && (hasUnknown)) or (hasUnknown)
			if (avaliableRect.x >= 0) {
				return ImVec2(avaliableRect.x, maxHeight);
			}
			return ImVec2(ElementScaleUnknown, maxHeight);
		}

		virtual void render(const ImVec2 &avaliableRect) override {

			bool hasFit = false, hasExtend = false;
			float fitReqWidth = 0.0;
			float extendWidth = 0.0;
			float totalScales = 0.0;

			float actual_av_width = avaliableRect.x == -1 ? ImGui::GetContentRegionAvail().x : avaliableRect.x;

			for (unsigned int i = 0; i < _dist.size(); i++) {
				if (_dist[i] >= 0) {
					totalScales += _dist[i];
				}
				else if (_dist[i] == ElementScaleFit) {
					hasFit = true;
					float temp_itemwidth = _children[i]->estimateSize(ImVec2(actual_av_width, avaliableRect.y)).x;
					if (temp_itemwidth < 0) {
						fitReqWidth += FIT_ELEMENT_UNKNOWN_SIZE_FALLBACK;
					}
					else {
						fitReqWidth += temp_itemwidth;
					}
				}
				else if (_dist[i] == ElementScaleExtend) {
					if (hasExtend) {
						//bloom
					}
					hasExtend = true;
				}
				else if (_dist[i] == ElementScaleUnknown) {
					IM_ASSERT_USER_ERROR(0, "ElementScaleUnknown cannot be used in distribution policy.");
				}
			}

			

			if (hasExtend) {
				// re-ask every item
				float neededWidth = 0.0;
				bool extendServed = false;
				for (unsigned int i = 0; i < _dist.size(); i++) {
					if ((_dist[i] >= 0) || (_dist[i] == ElementScaleFit) || (extendServed)) {
						float temp_itemwidth = _children[i]->estimateSize(ImVec2(actual_av_width, avaliableRect.y)).x;
						neededWidth += temp_itemwidth < 0 ? FIT_ELEMENT_UNKNOWN_SIZE_FALLBACK :
							min(temp_itemwidth, actual_av_width);
					}
					else if (!extendServed) {
						extendServed = true;
					}
				}
				extendWidth = actual_av_width - neededWidth;
			}
			else {
				// if not hasExtend, fit would be served first
				actual_av_width = max(actual_av_width - fitReqWidth, 0.0f);
			}

			if (hasExtend) {
				bool extendServed = false;
				float consumedWidth = 0.0;
				float cx = ImGui::GetCursorPosX();

				for (unsigned int i = 0; i < _children.size(); i++) {
					//const RBaseObject *c = _children[i];
					float thisWidth = 200;

					if ((_dist[i] >= 1) || (_dist[i] == ElementScaleFit) || (extendServed)) {
						float temp_itemwidth = _children[i]->estimateSize(ImVec2(actual_av_width, avaliableRect.y)).x;
						thisWidth = temp_itemwidth < 0 ? 10 : min(temp_itemwidth, actual_av_width);
					}
					else if (!extendServed) {
						extendServed = true;
						thisWidth = extendWidth;
					}
					if (i > 0) {
						ImGui::SameLine(cx + consumedWidth);
					}
					_children[i]->render(ImVec2(thisWidth, avaliableRect.y));
					consumedWidth += thisWidth;
				}
			}
			else {
				float consumedWidth = 0.0;
				float cx = ImGui::GetCursorPosX();
				for (unsigned int i = 0; i < _children.size(); i++) {
					//const RBaseObject *c = _children[i];
					float thisWidth = 200;
					if (_dist[i] == ElementScaleFit) {
						float temp_itemwidth = _children[i]->estimateSize(ImVec2(actual_av_width, avaliableRect.y)).x;
						if (temp_itemwidth < 0) {
							temp_itemwidth = FIT_ELEMENT_UNKNOWN_SIZE_FALLBACK;
						}
						thisWidth = temp_itemwidth;
					}
					else {
						thisWidth = actual_av_width * _dist[i] / totalScales;
					}
					if (i > 0) {
						ImGui::SameLine(cx + consumedWidth);
					}
					_children[i]->render(ImVec2(thisWidth, avaliableRect.y));
					consumedWidth += thisWidth;
				}
			}
			//ImGui::NewLine();
		}


	};

	class TimeoutException : public exception {
	private:
		string message;
	public:
		TimeoutException(const char* msg) :
			message(msg) {}

		const char* what() const noexcept {
			return message.c_str();
		}
	};

	template<class Tr>
	class AsyncRespond {
		template<class>
		friend class AsyncRespond;
		function<Tr(IGBoost::RBaseObject *)> _rsp;
		function<void(IGBoost::RBaseObject *, const Tr &)> _cmpt;
		int _timeoutMilliseconds;
		function<void(IGBoost::RBaseObject *)> _timeout;
		function<void(IGBoost::RBaseObject *, exception_ptr)> _error;

	public:

		AsyncRespond(
			function<Tr(IGBoost::RBaseObject *)> rsp = nullptr,
			function<void(IGBoost::RBaseObject *, exception_ptr)> error = nullptr
		) : _rsp(rsp), _cmpt(nullptr), _timeoutMilliseconds(-1), _timeout(nullptr),
			_error(error)
		{}

		AsyncRespond(std::nullptr_t) : AsyncRespond() {}

		explicit operator bool() const noexcept {
			return _rsp != nullptr;
		}

		bool operator==(std::nullptr_t) const {
			return _rsp == nullptr;
		}

		bool operator!=(std::nullptr_t) const {
			return _rsp != nullptr;
		}

		template<class U, typename std::enable_if<std::is_convertible<U, Tr>::value>::type* = nullptr>
		AsyncRespond& operator=(AsyncRespond<U>& other) {
			static_assert(std::is_same_v<Tr, std::any>,
				"Callback adapter only makes sense for lvalue typed as AsyncRespond<std::any>");
			_rsp = other._rsp;
			_cmpt = [cb = other._cmpt](IGBoost::RBaseObject *obj, const std::any& value) {
				cb(obj, std::any_cast<const U>(value));
			};
			_timeoutMilliseconds = other._timeoutMilliseconds;
			_timeout = other._timeout;
			_error = other._error;
			return *this;
		}

		AsyncRespond& operator=(std::nullptr_t) noexcept {
			_rsp = nullptr;
			return *this;
		}

		AsyncRespond& onCompleted(function<void(IGBoost::RBaseObject *, const Tr &)> cmpt) {
			_cmpt = cmpt;
			return *this;
		}

		AsyncRespond& onError(function<void(IGBoost::RBaseObject *, std::exception_ptr)> error) {
			_error = error;
			return *this;
		}

		AsyncRespond& setTimeout(int waitMilliseconds, function<void(IGBoost::RBaseObject *)> onTimeout = nullptr) {
			if (waitMilliseconds <= 0) {
				waitMilliseconds = -1;
				_timeout = nullptr;
				return *this;
			}
			_timeoutMilliseconds = waitMilliseconds;
			_timeout = onTimeout;
			return *this;
		}

		void run(IGBoost::RBaseObject *obj) {
			std::thread([=]() {
				try {
					promise<Tr> prmsRes;
					future<Tr> fRes = prmsRes.get_future();
					thread([this, res = std::move(prmsRes), obj]() mutable {
						try {
							res.set_value(_rsp(obj));
						}
						catch (...) {
							res.set_exception(std::current_exception());
						}
					}).detach();

					if (_timeoutMilliseconds > 0) {
						auto status = fRes.wait_for(chrono::milliseconds(_timeoutMilliseconds));
						if (status == future_status::timeout) {
							throw TimeoutException("Timeout");
						}
					}

					// force get before onCompleted check to ensure throw propagates
					Tr realRes = fRes.get();
					if (_cmpt) {
						_cmpt(obj, realRes);
					}
				}
				catch (const TimeoutException &) {
					if (_timeout) {
						_timeout(obj);
					}
				}
				catch (...) {
					if (_error) {
						_error(obj, std::current_exception());
					}
					else {
						std::rethrow_exception(std::current_exception());
					}
				}
			}).detach();
		}
	};

	class Button : public RObject<Button> {
		//friend class RObject<Button>;
		string _label;
		bool _defaultEnable;
		volatile bool _enabled;
		function<void(IGBoost::Button *obj)> _onClickSync;
		AsyncRespond<std::any> _onClickAsync;
		ImVec2 _size;

		ImVec2 _calcItemSize(const ImVec2 &avaliableSize, const ImVec2 &desireSize, const ImVec2 &defaultSize) const {
			float x = 0.0, y = 0.0;
		
			if (desireSize.x == -1) {
				x = defaultSize.x;
			}
			else if (desireSize.x == -2) {
				x = avaliableSize.x == -1 ? defaultSize.x : ImMin(avaliableSize.x, defaultSize.x);
			}
			else if (desireSize.x == -3) {
				x = avaliableSize.x == -1 ? defaultSize.x : ImMax(avaliableSize.x, defaultSize.x);
			}
			else {
				x = avaliableSize.x == -1 ? desireSize.x : ImMin(avaliableSize.x, desireSize.x);
			}

			if (desireSize.y == -1) {
				y = defaultSize.y;
			}
			else if (desireSize.y == -2) {
				y = avaliableSize.y == -1 ? defaultSize.y : ImMin(avaliableSize.y, defaultSize.y);
			}
			else if (desireSize.y == -3) {
				y = avaliableSize.y == -1 ? defaultSize.y : ImMax(avaliableSize.y, defaultSize.y);
			}
			else {
				y = avaliableSize.y == -1 ? desireSize.y : ImMin(avaliableSize.y, desireSize.y);
			}
			return ImVec2(x, y);
		}
		
	public:
		Button(string label, bool defaultEnable = true,
			function<void(IGBoost::Button *)> onClickSync = nullptr,
			const ImVec2 &size = ImVec2(-1,-1)) :
			_label(label), _defaultEnable(defaultEnable), _enabled(defaultEnable),
			_onClickSync(onClickSync), _onClickAsync(nullptr), _size(size)
		{

		}

		inline bool isEnabled() const { return _enabled; }
		inline void setEnable(bool newState) {
			_enabled = newState;
		}
		inline void setLabel(string newLabel) {
			_label = newLabel;
		}

		virtual inline ImVec2 estimateSize(const ImVec2 &avaliableRect = ImVec2(-1, -1)) const override {
			const ImGuiStyle& style = ImGui::GetStyle();
			const char* label_end = ImGui::FindRenderedTextEnd(_label.c_str());
			const ImVec2 label_size = ImGui::CalcTextSize(_label.c_str(), label_end, false);

			ImVec2 size = _calcItemSize(avaliableRect, _size, ImVec2(label_size.x + style.FramePadding.x * 2.0f, label_size.y + style.FramePadding.y * 2.0f));
			return size;
		}

		virtual void render(const ImVec2 &rect) override {
			bool capturedEnabled = isEnabled();
			if (!capturedEnabled) { ImGui::BeginDisabled(); }
			ImGui::PushID(_acting_id);
			if (ImGui::Button(_label.c_str(), estimateSize(rect))) {
				if (_onClickSync || _onClickAsync) {
					if (_onClickSync) {
						_onClickSync(this);
					}
					if (_onClickAsync) {
						_onClickAsync.run(this);
					}
				}
			}
			ImGui::PopID();
			if (!capturedEnabled) { ImGui::EndDisabled(); }
		}

		template<typename R>
		Button& attchOnClickAsync(AsyncRespond<R> onClickAsync) {
			_onClickAsync = onClickAsync;
			return *this;
		}
	};


}