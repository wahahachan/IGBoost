#define no_init_all deprecated
#include "IGBoost.h"
#include <iostream>

#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_opengl3.h"

#include "SDL3/SDL.h"
#include "SDL3/SDL_opengl.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <GL/gl.h>
#include <tchar.h>

using namespace std;
using namespace IGBoost;

SDL_Window* gWindow = nullptr;
SDL_GLContext gGLContext = nullptr;
ImGuiContext*  guiContext = nullptr;
ImFont* fontNub = nullptr, *fontUI = nullptr;
ImVec2 initWindowsSize, currentWindowsSize;


int ImGuiInit_SDLOGL3() {
	// Setup SDL
	// [If using SDL_MAIN_USE_CALLBACKS: all code below until the main loop starts would likely be your SDL_AppInit() function]
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
	{
		printf("Error: SDL_Init(): %s\n", SDL_GetError());
		return 1;
	}

	// GL 3.0 + GLSL 130
	const char* glsl_version = "#version 130";
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);

	// Create window with graphics context
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
	SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
	float main_scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
	SDL_WindowFlags window_flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY;
	currentWindowsSize = initWindowsSize = ImVec2(trunc(850 / main_scale), trunc(770 / main_scale));
	gWindow = SDL_CreateWindow("Demo", (int)initWindowsSize.x, (int)initWindowsSize.y, window_flags);
	if (gWindow == nullptr)
	{
		printf("Error: SDL_CreateWindow(): %s\n", SDL_GetError());
		return 1;
	}
	gGLContext = SDL_GL_CreateContext(gWindow);
	if (gGLContext == nullptr)
	{
		printf("Error: SDL_GL_CreateContext(): %s\n", SDL_GetError());
		return 1;
	}

	SDL_GL_MakeCurrent(gWindow, gGLContext);
	SDL_GL_SetSwapInterval(1); // Enable vsync
	SDL_SetWindowPosition(gWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
	SDL_ShowWindow(gWindow);

	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	guiContext = ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); //(void)io;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
	//io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

	//io.Fonts->AddFontDefaultVector();
	fontUI = io.Fonts->AddFontFromFileTTF("D:\\ADT\\workspace\\guitest\\Flight3\\Release\\DMSans.ttf");
	fontNub = io.Fonts->AddFontFromFileTTF("D:\\ADT\\workspace\\guitest\\Flight3\\Release\\RobotoCondensed.ttf");



	// Setup Dear ImGui style
	//ImGui::StyleColorsDark();
	ImGui::StyleColorsLight();

	// Setup scaling
	ImGuiStyle& style = ImGui::GetStyle();
	style.ScaleAllSizes(main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
	style.FontScaleDpi = main_scale;        // Set initial font scale. (in docking branch: using io.ConfigDpiScaleFonts=true automatically overrides this for every window depending on the current monitor)
	style.FontSizeBase = 16.0f;

	// Setup Platform/Renderer backends
	ImGui_ImplSDL3_InitForOpenGL(gWindow, gGLContext);
	ImGui_ImplOpenGL3_Init(glsl_version);

	glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);

	return 0;
}

#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")
int main() {
	ImGuiInit_SDLOGL3();
	ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
	ImGuiIO& io = ImGui::GetIO();

	AsyncRespond<std::string> rb(
		[](IGBoost::RBaseObject *obj) {
		std::this_thread::sleep_for(std::chrono::seconds(2));
		return std::string("Delayed hello!");
	});

	HorizontalLayouter testLine1({
		SingleElement([](const ImVec2&) {
			ImGui::Text("Hello 1");  }, [](const ImVec2&) { return ImVec2(85,-1);  }
		).make(),
		SingleElement([](const ImVec2&) {
			ImGui::Bullet();
			ImGui::Text("??J?");
			},
			[](const ImVec2&) { return ImVec2(88,-1); }
		).make(),
		SingleElement([](const ImVec2& sse) {
			//ImGui::SetNextItemWidth(60);
			ImGui::Button("Hello 1", ImVec2(80, 0));
			},[](const ImVec2&) {
				return ImVec2(80,-1);
			}
		).make(),
		}, {1,1, ElementScaleFit});
	HorizontalLayouter testLine2({
		SingleElement([](const ImVec2&) {
			ImGui::Text("Hello 1");  }, [](const ImVec2&) { return ImVec2(85,-1);  }
		).make(),
		SingleElement([](const ImVec2&) {
			ImGui::Bullet();
			ImGui::Text("??J?");
			},
			constSizeEstimator(88, -1)
			//[](const ImVec2&) { return ImVec2(88,-1); }
		).make(),
		Button("Hello 1", true, [](IGBoost::Button *obj) noexcept {}).make(),

		}, { 1,1, ElementScaleFit });

	FloatingElement plusButton(
		Button("+", true, nullptr, ImVec2(50,50)).make(), Anchor::BottomRight, ImVec2(-20, -20)
	);
	
	IGBoost::Rectangle panel1(ImVec2(140, 80), RectDecorator(),
		SingleElement([](const ImVec2&) { 
			ImGui::Text("Line 1"); 
			ImGui::SameLine();
			ImGui::Text("small");
			static int i1 = 0;
			ImGui::SliderInt("slider int", &i1, -1, 3);
			ImGui::Text("Once upon a time...");
	}).make());
	
	IGBoost::Rectangle panel2(ImVec2(260, 200), 
		RectDecorator()
			.setBgColor(IM_COL32(204,217,215,255))
			.setBorderColor(IM_COL32(98, 105, 104, 255))
			.setBorderSize(1.4)
			.setRounding(3)
			.setMargin(3)
			.setPadding(6)
			.enableShadow(true),
		SingleElement([](const ImVec2&) {
		ImGui::Text("Line 1");
		ImGui::SameLine();
		ImGui::Text("small");
		ImGui::SetNextItemWidth(60);
		static int i1 = 0;
		ImGui::SliderInt("slider int", &i1, -1, 3);
		ImGui::Text("Once upon a time...");
	}, constSizeEstimator(139,78)).make(),
		IGBoost::HorizontalAlignment::Center, IGBoost::VerticalAlignment::Bottom);
		
    std::cout << "Hello World!\n";
	ImGui::GetStyle().FrameRounding = 2.0f;
	
	bool done = false;
	while (!done) {
		if (SDL_GetWindowFlags(gWindow) & SDL_WINDOW_MINIMIZED) {
			SDL_Delay(65);
		}
		else {
			SDL_Delay(25);
		}
		SDL_Rect gRect;
		SDL_GetWindowSafeArea(gWindow, &gRect);

		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			ImGui_ImplSDL3_ProcessEvent(&event);
			if (event.type == SDL_EVENT_QUIT)
				done = true;
			if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == SDL_GetWindowID(gWindow))
				done = true;
			if (event.type == SDL_EVENT_WINDOW_RESIZED) {
				currentWindowsSize = ImVec2((float)event.window.data1, (float)event.window.data2);
			}
		}


		// Start the Dear ImGui frame
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();


		if (ImGui::Begin("Debug1", 0, ImGuiWindowFlags_HorizontalScrollbar)) {
			/*if (ImGui::BeginMenuBar()) {
				if (ImGui::BeginMenu("File")) {
					if (ImGui::MenuItem("Create")) {
					}
					ImGui::EndMenu();
				}
				ImGui::EndMenuBar();
			}*/

			testLine1.render(ImVec2(-1, -1));
			plusButton.render();
			testLine2.render(ImVec2(-1, -1));
			panel1.render();
			ImGui::SameLine();
			panel2.render();
			ImGui::SameLine();
			ImGui::Button("Right side");
			ImGui::Text("And the next line is here. FYI.");
			static int mi;
			if (ImGui::SliderInt("margin", &mi, 0, 8)) {
				panel2.rectDecorator().setMargin((float)mi);
			}
			static int pi;
			if (ImGui::SliderInt("padding", &pi, 0, 8)) {
				panel2.rectDecorator().setPadding((float)pi);
			}
			static float ang = 300.0;
			if (ImGui::SliderFloat("angle", &ang, 0, 360)) {
				panel2.rectDecorator().setShadow(nullopt, ang);
			}
			static float rad = 4.0;
			if (ImGui::SliderFloat("radius", &rad, 0, 5)) {
				panel2.rectDecorator().setShadow(nullopt, nullopt, rad);
			}
			static float sstr = 4.0;
			if (ImGui::SliderFloat("Strength", &sstr, 0, 10)) {
				panel2.rectDecorator().setShadow(nullopt, nullopt, nullopt, sstr);
			}
		}
		ImGui::End();
		

		// Rendering
		ImGui::Render();
		glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
		glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
		glClear(GL_COLOR_BUFFER_BIT);
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
		SDL_GL_SwapWindow(gWindow);
	}

	// Cleanup
	// [If using SDL_MAIN_USE_CALLBACKS: all code below would likely be your SDL_AppQuit() function]
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplSDL3_Shutdown();
	ImGui::DestroyContext();

	SDL_GL_DestroyContext(gGLContext);
	SDL_DestroyWindow(gWindow);
	SDL_Quit();
	return 0;
}