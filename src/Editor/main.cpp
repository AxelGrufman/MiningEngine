#include <iostream>
#include <glad/gl.h>  
#include <GLFW/glfw3.h>
#include <string>
#include <flecs.h>
#include <Windows.h>
#include <vector>
#include <utility>
#include <algorithm>

#include "Engine.h"
#include "Rendering/shader.h"
#include "ECS/Components/CameraComponent.h"
#include "ECS/Components/TransformComponent.h"
#include "ECS/Components/MeshComponent.h"
#include "ECS/Components/PlayerComponent.h"
#include "ECS/Components/ScriptComponent.h"
#include "Rendering/Renderer.h"
#include "Scene/scene.h"
#include "Assets/MeshManager.h"
#include "EngineContext.h"
#include "Logic/Controllers/FlyingCameraController.h"
#include "Scene/SceneLoader.h"
#include "Scene/SceneBuilder.h"
#include "Game.h"
#include "Assets/AssetPaths.h"
#include "Scene/SceneSaver.h"

#include "Scripting/DotNetHost.h"
#include "Scripting/ScriptEngine.h"
#include "Systems/EditorEntityActions.h"

#include "UI/EditorUI.h"
#include "EditorContext.h"

void cleanup(GLFWwindow* window, Shader& shader)
{
	shader.destroy();
	if (window != nullptr)
		glfwDestroyWindow(window);

	glfwTerminate();
}

GLFWwindow* createWindow(int width, int height, const char* title)
{
	if (!glfwInit())
	{
		std::cerr << "Failed to initialize GLFW!" << std::endl;
		return nullptr;
	}	
	GLFWwindow* window;
	window = glfwCreateWindow(width, height, title, nullptr, nullptr);
	
	if (!window)
	{
		std::cerr << "Failed to create GLFW window!" << std::endl;
		glfwTerminate();
		return nullptr;
	}
	
	glfwMakeContextCurrent(window);
	
	if (!gladLoadGL(glfwGetProcAddress))
	{
		std::cerr << "Failed to initialize GLAD!\n";
		glfwDestroyWindow(window);
		glfwTerminate();
		return nullptr;
	}
	
	glEnable(GL_DEPTH_TEST);
	//glEnable(GL_CULL_FACE);
	//glCullFace(GL_BACK);
	
	return window;
}

int main()
{
	SetConsoleOutputCP(CP_UTF8);
	
	Engine engine;
	EngineContext& context = engine.getContext();

	if (!engine.initializeScripting())
		return -1;
	
	GLFWwindow* window = createWindow(800, 600, "MiningEngine");
	if (!window)
		return -1;
	
	AssetPaths::initialize("EngineAssets", "GameAssets");
	
	Scene scene;
	context.window = window;
	context.input.initialize(window);
	
	EditorUI editorUI;
	if (!editorUI.initialize(window))
	{
		std::cerr << "Failed to initialize EditorUI!\n";
		return -1;
	}
	
	EditorContext editorContext{scene, context.meshManager, context.materialManager, context.textureManager, context.inputRecorder, {}, {}};
	const auto managedDirectory = DotNetHost::getExecutableDirectory() / "Managed";
	editorContext.scriptBuildManager.emplace(std::filesystem::absolute("src/MiningGame.Managed/MiningGame.csproj"), managedDirectory / "GameBuild", managedDirectory / "Game" / "MiningGame.dll");
	if (!editorContext.scriptBuildManager->initialize(context.scriptEngine))
	{
		std::cerr << "Failed to discover gameplay scripts!\n";
	}
	
	// EDITOR INputs
	InputMappingContext editor;
	editor.name = "Editor";
	editor.enabled = true;
	editor.priority = 10;

	editor.bindMouseButton("EditorCameraLook", GLFW_MOUSE_BUTTON_RIGHT);
	editor.bindMouseMotion("Look");
	editor.bindKey("Perspective", GLFW_KEY_P);
	editor.bindKey("Orthographic", GLFW_KEY_O);
	
	context.inputMappings.addContext(editor);
	
	//---------
	
	MiningGame::initialize(context.inputMappings);
	
	float deltaTime = 0.0f;
	
	FlyingCameraController editorCameraController;
	FlyingCameraController playerCameraController;
	FlyingCameraController player2CameraController;
	bool editorLooking = false;
	bool splitScreenEnabled = false;
	bool gameInputCaptured = false;
	
	flecs::entity editorCameraEntity = scene.createEntity("EditorCamera");
	editorCameraEntity.set<CameraComponent>({});
	editorCameraEntity.get_mut<TransformComponent>().position = {0.0f, 3.0f, 13.5f};
	
	flecs::entity player1Entity;
	flecs::entity player2Entity;

	auto findPlayers = [&]()
	{
		player1Entity = flecs::entity{};
		player2Entity = flecs::entity{};

		scene.getWorld().each([&](flecs::entity entity, const PlayerComponent& player)
		{
			if (player.playerIndex == 1)
			{
				player1Entity = entity;
			}
			else if (player.playerIndex == 2)
			{
				player2Entity = entity;
			}
		});
	};
	
	auto isValidPlayer = [](flecs::entity entity) -> bool
	{
		return entity.is_alive() && entity.has<PlayerComponent>() && entity.has<TransformComponent>() && entity.has<CameraComponent>();
	};
	
	auto stopPlayMode = [&]()
	{
		context.scriptEngine.stopSceneSession();
		engine.stopPlayMode();
		context.inputMappings.setContextEnabled("Editor", true);
		context.inputMappings.setContextEnabled("Player1", false);
		context.inputMappings.setContextEnabled("Player2", false);
		splitScreenEnabled = false;
		gameInputCaptured = false;
		context.inputRecorder.stopRecording();
		context.inputRecorder.stopPlayback();
	};
	
	auto startScripting = [&]() -> bool
	{
		if (!editorContext.scriptBuildManager)
			return false;

		return context.scriptEngine.startSceneSession(scene, editorContext.scriptBuildManager->getActiveAssemblyPath());
	};
	
	auto restoreSceneState = [&](const SceneData& state) -> bool
	{
		const bool wasPlaying = engine.getMode() == EngineMode::Play;

		if (wasPlaying)
		{
			context.scriptEngine.stopSceneSession();
		}

		editorContext.restoreState(state);
		findPlayers();

		if (wasPlaying)
		{
			if (!isValidPlayer(player1Entity) || !startScripting())
			{
				stopPlayMode();
				return false;
			}
		}

		return true;
	};
	
	//-----------Temp inputs subscribs -----{
	context.inputMappings.subscribe("Editor", "Perspective", InputPhase::Started, [&](const InputActionEvent&)
	{
		editorCameraEntity.get_mut<CameraComponent>().setProjectionMode(CameraComponent::ProjectionMode::Perspective);
	});
	context.inputMappings.subscribe("Editor","Orthographic", InputPhase::Started, [&](const InputActionEvent&)
	{
		editorCameraEntity.get_mut<CameraComponent>().setProjectionMode(CameraComponent::ProjectionMode::Orthographic);
	});
	context.inputMappings.subscribe("Editor", "EditorCameraLook", InputPhase::Started, [&](const InputActionEvent&)
	{
		editorLooking = true;
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		context.input.resetMouseTracking();
	});
	context.inputMappings.subscribe("Editor", "EditorCameraLook", InputPhase::Canceled, [&](const InputActionEvent&)
	{
		editorLooking = false;
		if (engine.getMode() == EngineMode::Editor)
		{
			glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
			context.input.resetMouseTracking();
		}
	});
	context.inputMappings.subscribe("Editor", "Look", InputPhase::Performed, [&](const InputActionEvent& event)
	{
		if (editorLooking)
		{
			auto& transform = editorCameraEntity.get_mut<TransformComponent>();

			editorCameraController.applyLook(transform, event.value);
		}
	});
	context.inputMappings.subscribe( "Player1", "Look", InputPhase::Performed, [&](const InputActionEvent& event)
	{
		if (!isValidPlayer(player1Entity))
			return;
		
		auto& transform = player1Entity.get_mut<TransformComponent>();
		playerCameraController.applyLook(transform, event.value);
	});
	context.inputMappings.subscribe("Player1", "Move", InputPhase::Performed, [&](const InputActionEvent& event)
	{
		if (!isValidPlayer(player1Entity))
			return;
		
		auto& transform = player1Entity.get_mut<TransformComponent>();
		playerCameraController.applyMovement(transform, event.value, deltaTime);
	});
	context.inputMappings.subscribe("Player1", "Vertical", InputPhase::Performed, [&](const InputActionEvent& event)
	{
		if (!isValidPlayer(player1Entity))
			return;
		
		auto& transform = player1Entity.get_mut<TransformComponent>();
		playerCameraController.applyVerticalMovement(transform, event.value.x, deltaTime);
	});
	context.inputMappings.subscribe("Player2", "Move", InputPhase::Performed, [&](const InputActionEvent& event)
	{
		if (!isValidPlayer(player2Entity))
			return;
		
		auto& transform = player2Entity.get_mut<TransformComponent>();
		player2CameraController.applyMovement(transform, event.value, deltaTime);
	});
	context.inputMappings.subscribe("Player2", "KeyboardLook", InputPhase::Performed, [&](const InputActionEvent& event)
	{
		if (!isValidPlayer(player2Entity))
			return;
		
		auto& transform = player2Entity.get_mut<TransformComponent>();
		player2CameraController.applyKeyboardLook(transform, event.value, deltaTime);
	});
	context.inputMappings.subscribe("Player2", "Vertical", InputPhase::Performed, [&](const InputActionEvent& event)
	{
		if (!isValidPlayer(player2Entity))
			return;
		
		auto& transform = player2Entity.get_mut<TransformComponent>();
		player2CameraController.applyVerticalMovement(transform, event.value.x, deltaTime);
	});
	//---------------------------------------}
	
	if (!context.shader.load("engine://Shaders/basic3d.vert", "engine://Shaders/basic.frag"))
	{
		cleanup(window, context.shader);
		return -1;
	}
	editorContext.shaderReloadManager.registerShader(context.shader);
	
	const std::string startupScenePath = "game://Scenes/scene1.mscene";
	auto sceneData = SceneLoader::load(startupScenePath);

	if (sceneData)
	{
		SceneBuilder::buildEntities(scene, *sceneData, context.meshManager, context.textureManager, context.materialManager);
		findPlayers();
		std::cout << "Loaded scene: " << sceneData->name << '\n';
	}
	else
	{
		std::cerr << "Failed to load scene!\n";
	}
	
	Mesh* cameraMarkerMesh = context.meshManager.loadMesh("engine://EditorModels/MatineeCam_SM.obj");
	double lastFrameTime = glfwGetTime();
	
	auto renderEditorScene = [&](int width, int height)
	{
		auto& camera = editorCameraEntity.get_mut<CameraComponent>();
		const auto& transform = editorCameraEntity.get<TransformComponent>();

		camera.setAspectRatio(static_cast<float>(width) / height);

		context.renderer.renderScene(scene, camera, transform, context.shader,{});
		context.renderer.renderCameraMarkers(scene, camera, transform, context.shader, cameraMarkerMesh, editorCameraEntity);
	};
	
	editorContext.renderEditorScene = renderEditorScene;
	if (sceneData)
	{
		editorContext.currentScenePath = startupScenePath;
	}
	
	editorContext.renderGameScene = [&](flecs::entity cameraEntity, int width, int height)
	{
		if (width <= 0 || height <= 0)
			return;

		if (!cameraEntity.is_alive() || !cameraEntity.has<CameraComponent>() || !cameraEntity.has<TransformComponent>())
		{
			return;
		}
		auto camera = cameraEntity.get<CameraComponent>();
		const auto& transform = cameraEntity.get<TransformComponent>();
		camera.setAspectRatio(static_cast<float>(width) / height);
		context.renderer.renderScene(scene, camera, transform, context.shader,{cameraEntity});
	}; 
	
	
	//----------------------------------------------------------------------------------
	
	while (engine.isRunning())
	{		
		if (editorContext.restoreStateRequested)
		{
			editorContext.restoreStateRequested = false;

			if (editorContext.savedState.has_value())
			{
				restoreSceneState(*editorContext.savedState);
			}
		}
		
		if (editorContext.toggleRecordingRequested)
		{
			editorContext.toggleRecordingRequested = false;

			if (context.inputRecorder.isRecording())
			{
				context.inputRecorder.stopRecording();

				std::cout << "Recording stopped. Recorded " << context.inputRecorder.getRecording().frames.size() << " frames.\n";
			}
			else if (engine.getMode() == EngineMode::Play)
			{
				context.inputRecorder.startRecording(SceneSaver::capture(scene, context.meshManager, context.materialManager));

				std::cout << "Recording started!\n";
			}
		}
		
		if (editorContext.togglePlaybackRequested)
		{
			editorContext.togglePlaybackRequested = false;

			if (context.inputRecorder.isPlayingBack())
			{
				context.inputRecorder.stopPlayback();

				std::cout << "Playback stopped!\n";
			}
			else if (engine.getMode() == EngineMode::Play && context.inputRecorder.hasRecording() && !context.inputRecorder.isRecording())
			{
				if (restoreSceneState(context.inputRecorder.getRecording().initialState))
				{
					if (context.inputRecorder.startPlayback())
					{
						std::cout << "Playback started!\n";
					}
				}
			}
		}
		
		double currentTime = glfwGetTime();
		deltaTime = static_cast<float>(currentTime - lastFrameTime);
		lastFrameTime = currentTime;
		
		glfwPollEvents();
		const bool blockKeyboard = editorUI.wantsKeyboardInput();
		
		for (const KeyEvent& event : context.input.getKeyEvents())
		{
			if (engine.getMode() == EngineMode::Play && gameInputCaptured && event.key == GLFW_KEY_F1 && event.action == GLFW_PRESS)
			{
				if (context.input.isKeyDown(GLFW_KEY_LEFT_SHIFT) || context.input.isKeyDown(GLFW_KEY_RIGHT_SHIFT))
				{
					gameInputCaptured = false;

					glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
					context.input.resetMouseTracking();

					context.inputMappings.setContextEnabled("Player1", false);
					context.inputMappings.setContextEnabled("Player2", false);

					continue;
				}
			}
			
			if (blockKeyboard && event.action == GLFW_PRESS)
				continue;
			
			if (event.key == GLFW_KEY_F5 && event.action == GLFW_PRESS)
			{
				if (engine.getMode() == EngineMode::Editor)
				{
					findPlayers();
					if (!isValidPlayer(player1Entity))
					{
						std::cerr << "Cannot enter play mode: No valid Player 1!\n";
						continue;
					}
					
					if (!startScripting())
					{
						std::cerr << "Cannot enter play mode: Scripting error!\n";
						continue;
					}
					
					engine.enterPlayMode();
					gameInputCaptured = true;
					context.inputMappings.setContextEnabled("Editor", false);
					context.inputMappings.setContextEnabled("Player1", true);
				}
				else
				{
					stopPlayMode();
				}
			}
			if (event.key == GLFW_KEY_F6 && event.action == GLFW_PRESS && engine.getMode() == EngineMode::Play)
			{
				if (!splitScreenEnabled && !isValidPlayer(player2Entity))
				{
					std::cerr << "Cannot enable split-screen: No valid Player 2!\n";
					continue;
				}
				
				splitScreenEnabled = !splitScreenEnabled;
				context.inputMappings.setContextEnabled("Player2", splitScreenEnabled && gameInputCaptured);
				std::cout << "Split-screen: " << (splitScreenEnabled ? "ON" : "OFF") << '\n';
			}
			
		}

		if (context.inputRecorder.isPlayingBack())
		{
			const float realDeltaTime = deltaTime;

			context.inputRecorder.updatePlayback(realDeltaTime, [&](const RecordedFrame& frame)
			{
				deltaTime = frame.deltaTime;

				for (const auto& action : frame.actions)
				{
					context.inputMappings.dispatchAction(action);
				}
			});

			deltaTime = realDeltaTime;
		}
		else
		{
			std::vector<InputActionEvent> capturedActions;

			context.inputMappings.process(context.input, blockKeyboard, context.inputRecorder.isRecording() ? &capturedActions : nullptr);

			if (context.inputRecorder.isRecording())
			{
				std::erase_if(capturedActions, [](const InputActionEvent& event)
				{
					return event.context != "Player1" && event.context != "Player2";
				});

				context.inputRecorder.recordFrame(deltaTime, std::move(capturedActions));
			}
		}

		context.input.clearEvents();
		
		editorContext.shaderReloadManager.update();
		editorContext.assetReloadManager.update(context.meshManager, context.textureManager);
		
		if (engine.getMode() == EngineMode::Editor && editorContext.scriptBuildManager)
		{
			editorContext.scriptBuildManager->update(context.scriptEngine);
		}
		
		if (engine.getMode() == EngineMode::Play && context.scriptEngine.isSessionStarted())
		{
			if (!context.scriptEngine.updateSession(deltaTime))
			{
				std::cerr << "Play mode stopped: Scripting error!\n";

				stopPlayMode();
			}
		}
		
		if (engine.getMode() == EngineMode::Play && !isValidPlayer(player1Entity))
		{
			stopPlayMode();
			std::cerr << "Play mode stopped: Player 1 is invalid!\n";
		}
		
		if (splitScreenEnabled && !isValidPlayer(player2Entity))
		{
			splitScreenEnabled = false;
			context.inputMappings.setContextEnabled("Player2", false);

			std::cerr << "Split-screen disabled: Player 2 is invalid!\n";
		}
		
		int width, height;
		glfwGetFramebufferSize(window, &width, &height);
		glViewport(0, 0, width, height);
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		editorUI.beginFrame();
		editorContext.canEditScene = engine.getMode() == EngineMode::Editor;
		editorUI.draw(editorContext);
		editorUI.endFrame();
		
		if (editorContext.gameInputCaptureRequested)
		{
			editorContext.gameInputCaptureRequested = false;

			if (engine.getMode() == EngineMode::Play && !gameInputCaptured)
			{
				gameInputCaptured = true;

				glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
				context.input.resetMouseTracking();

				context.inputMappings.setContextEnabled("Player1", true);
				context.inputMappings.setContextEnabled("Player2", splitScreenEnabled);
			}
		}
		
		glfwSwapBuffers(window);
	}
	
	if (engine.getMode() == EngineMode::Play)
	{
		stopPlayMode();
	}
	editorUI.shutdown();
	context.materialManager.destroy();
	context.textureManager.destroy();
	context.meshManager.destroy();
	cleanup(window, context.shader);
	return 0;
}
