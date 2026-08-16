#pragma once

#include "imgui.h"
#include "imgui_internal.h"

#include <vector>
#include <functional>
#include <algorithm>
#include <future>
#include <any>


namespace IGBoost {

	using namespace std;

	ImVec2 stdSizeEstimator() {
		static ImGuiContext*  g = ImGui::GetCurrentContext();
		static ImGuiWindow* w = g->CurrentWindow;
		float avw = g->NextItemData.HasFlags & ImGuiNextItemDataFlags_HasWidth ? g->NextItemData.Width : w->DC.ItemWidth;
		return ImVec2(avw, -1);
	}

	ImVec2 stdSizeUnknown() {
		return ImVec2(-1, -1);
	}

	enum ElementScaleSpecial {
		ElementScaleUnknown = -1,
		ElementScaleFit = -2,
		ElementScaleExtend = -3,
	};

	const float FIT_ELEMENT_UNKNOWN_SIZE_FALLBACK = 10.0;

	function<void(const ImVec2&)> RSpacingFunc = [](const ImVec2&) {  ImGui::Spacing(); };

	class RBaseObject {
	public:
		RBaseObject() = default;
		virtual ~RBaseObject() {}
		virtual inline ImVec2 estimateSize() const = 0;
		virtual void render(const ImVec2 &rect) = 0;
		virtual RBaseObject* make() const & = 0;
		virtual RBaseObject* make() && = 0;
		virtual void release() = 0;
	};

	template <typename T>
	class RObject : public RBaseObject {
	public:
		using RBaseObject::RBaseObject;
		virtual ~RObject() {}

		virtual inline ImVec2 estimateSize() const override {
			return ImVec2(-1, -1);
		}

		//virtual void render(const ImVec2 &rect) const = 0;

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
		virtual inline ImVec2 estimateSize() const override {
			return ImVec2(0, 0);
		}
		virtual void render(const ImVec2 &rect) override {
			ImGui::Spacing();
		}
	};

	class SingleElement : public RObject<SingleElement> {
		friend class RObject<SingleElement>;
		function<void(const ImVec2&)> _rf;
		function<ImVec2()> _sizeEst;
	public:
		SingleElement(function<void(const ImVec2)> rf, function<ImVec2()> sizeEst = stdSizeEstimator) :
			_rf(rf), _sizeEst(sizeEst) {}

		virtual inline ImVec2 estimateSize() const override {
			return _sizeEst();
		}
		virtual void render(const ImVec2 &rect) override {
			_rf(rect);
		}
	};

	class HorizontalLayouter : public RObject<HorizontalLayouter> {
		friend class RObject<HorizontalLayouter>;
		vector<RBaseObject*> _children;
		vector<float> _dist;

		HorizontalLayouter(const HorizontalLayouter&) = default;

	public:

		HorizontalLayouter(vector<RBaseObject*> children, vector<float> dist = {}) :
			_children(children), _dist(dist) {
			if (_dist.size() < _children.size()) {
				std::fill_n(std::back_inserter(_dist), _children.size() - _dist.size(), 1.0f);
			}
		}

		//virtual ~HorizontalLayouter() = default;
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

		virtual inline ImVec2 estimateSize() const override {
			float fitReqWidth = 0.0;
			bool hasFit = false, hasUnknown = false;
			for (unsigned int i = 0; i < _dist.size(); i++) {
				if (_dist[i] >= 0) {
					// by scale
					hasUnknown = true;
				}
				else if (_dist[i] == ElementScaleUnknown) {
					// this should not happen
					hasUnknown = true;
				}
				else if (_dist[i] == ElementScaleFit) {
					hasFit = true;
					float temp_itemwidth = _children[i]->estimateSize().x;
					if (temp_itemwidth < 0) {
						fitReqWidth += FIT_ELEMENT_UNKNOWN_SIZE_FALLBACK;
					}
					else {
						fitReqWidth += temp_itemwidth;
					}
				}
				else if (_dist[i] == ElementScaleExtend) {
					return ImVec2(ElementScaleExtend, -1);
				}
			}
			if ((hasFit) && (!hasUnknown)) { return ImVec2(fitReqWidth, -1); }
			return ImVec2(-1, -1);
		}

		virtual void render(const ImVec2 &avaliableRect = ImVec2(-1, -1)) override {

			bool hasFit = false, hasExtend = false;
			float fitReqWidth = 0.0;
			float extendWidth = 0.0;
			float totalScales = 0.0;

			for (unsigned int i = 0; i < _dist.size(); i++) {
				if (_dist[i] >= 0) {
					totalScales += _dist[i];
				}
				else if (_dist[i] == ElementScaleFit) {
					hasFit = true;
					float temp_itemwidth = _children[i]->estimateSize().x;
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
			}

			float actual_av_width = avaliableRect.x == -1 ? ImGui::GetContentRegionAvail().x : avaliableRect.x;

			if (hasExtend) {
				// re-ask every item
				float neededWidth = 0.0;
				bool extendServed = false;
				for (unsigned int i = 0; i < _dist.size(); i++) {
					if ((_dist[i] >= 0) || (_dist[i] == ElementScaleFit) || (extendServed)) {
						float temp_itemwidth = _children[i]->estimateSize().x;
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
						float temp_itemwidth = _children[i]->estimateSize().x;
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
						float temp_itemwidth = _children[i]->estimateSize().x;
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
		//void (*_syncOnClick)(void);
		function<void(IGBoost::Button *obj)> _onClickSync;
		AsyncRespond<std::any> _onClickAsync;

	public:
		Button(string label, bool defaultEnable = true,
			function<void(IGBoost::Button *)> onClickSync = nullptr) :
			_label(label), _defaultEnable(defaultEnable), _enabled(defaultEnable),
			_onClickSync(onClickSync), _onClickAsync(nullptr)
		{

		}

		inline bool isEnabled() const { return _enabled; }
		inline void setEnable(bool newState) {
			_enabled = newState;
		}
		inline void setLabel(string newLabel) {
			_label = newLabel;
		}

		virtual inline ImVec2 estimateSize() const override {
			return ImVec2(-1, -1);
		}

		virtual void render(const ImVec2 &rect) override {
			bool capturedEnabled = isEnabled();
			if (!capturedEnabled) { ImGui::BeginDisabled(); }
			if (ImGui::Button(_label.c_str(), ImVec2(rect.x, 0))) {
				if (_onClickSync) {
					_onClickSync(this);
				}
				if (_onClickAsync) {
					_onClickAsync.run(this);
				}
			}
			if (!capturedEnabled) { ImGui::EndDisabled(); }
		}

		template<typename R>
		Button& attchOnClickAsync(AsyncRespond<R> onClickAsync) {
			_onClickAsync = onClickAsync;
			return *this;
		}
	};


}