#include "core/application.h"
#include "renderer/renderer.h"

#include "imgui.h"

#include <print>
#include <memory>

static DG::ApplicationSettings settings = {
	.windowWidth = 1280,
	.windowHeight = 720,
	.windowTitle = "Ant Sim"
};

class BaseLayer : public DG::Layer
{
public:
	void OnAttach() 
	{
		std::println("Layer is attached");
	}

	void OnDettach() 
	{
		std::println("Layer is dettached");
	}
		
	void OnUpdate(float deltaTime) 
	{
		DG::Renderer2D::Clear(1.0f, 0.5f, 0.5f, 1.0f);
	}

	void OnGuiDraw() 
	{
		static float testVariable = 2.5421f;

		ImGui::Begin("Application Parameters");
		ImGui::SliderFloat("Test Float", &testVariable, 0.0f, 5.0f);
		ImGui::End();
	}
};

class BaseApplication : public DG::Application
{
public:
	BaseApplication() : DG::Application(settings)
	{
		DG::Renderer2D::Init();

		PushLayer(std::make_unique<BaseLayer>());
	}
};

int main() 
{
	std::unique_ptr<DG::Application> app = std::make_unique<BaseApplication>();
	app->Run();

	return 0;
}