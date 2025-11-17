#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <numbers>
#include <typeinfo>
#include <stdexcept>

#include <cstdio>
#include <cstdlib>

#include "../support/error.hpp"
#include "../support/program.hpp"
#include "../support/checkpoint.hpp"
#include "../support/debug_output.hpp"

#include "../vmlib/vec4.hpp"
#include "../vmlib/mat44.hpp"
#include "camera.hpp"
#include "cone.hpp"
#include "prism.hpp"
#include "cylinder.hpp"
#include "loadobj.hpp"
#include "Object.hpp"
#include "defaults.hpp"
#include "InputHandler.hpp"
#include "TextHandler.hpp"
#include "Button.hpp"
#include "ParticleSystem.hpp"
#include "Particle.hpp"
//#define ENABLE_MEASUREMENTS
namespace
{
	constexpr char const* kWindowTitle = "COMP3811 - CW2";

	enum cameraMode {
		TRACKING,
		THIRD_PERSON,
		FIRST_PERSON
	};

	bool splitScreen = false;

	cameraMode leftCameraMode = FIRST_PERSON;
	cameraMode rightCameraMode = THIRD_PERSON;

	// Creates the camera object and sets the initial position
	Camera fitstPersonCamera(60.f, 0.1f, 100.f, { 0.f,3.f,0.f }, true);

	Camera trackingCamera(60.f, 0.1f, 100.f, { 3.f, 0.3f, -4.f }, false);

	Camera thirdPersonCamera(60.f, 0.1f, 100.f, { 0.f,0.f,0.f }, false);
	
	void glfw_callback_error_( int, char const* );

	void glfw_callback_key_( GLFWwindow*, int, int, int, int );

	void glfw_callback_mouse_(GLFWwindow*, double, double);

	void glfw_callback_mouse_input_(GLFWwindow*, int, int, int);

	struct GLFWCleanupHelper
	{
		~GLFWCleanupHelper();
	};
	struct GLFWWindowDeleter
	{
		~GLFWWindowDeleter();
		GLFWwindow* window;
	};

	InputHandler inputHandler;


	bool isAnimating = false;
	bool isPaused = false;
	Vec3f initialRocketPosition = { 1.1f, 0.3f, 4.f };

	
	Vec3f RocketPosition = initialRocketPosition;
	Vec3f InitialVelocity = Vec3f{ 0.f, 2.f, 0.f };

	Object rocket(Vec3f{ 0.f, 0.f, 0.f }, Vec3f{ 0.f, 0.f, 0.f });
	Vec3f rocketVelocity = InitialVelocity;
	float horizontalVelocity = 0.f; // Initial horizontal velocity in x direction
	float verticalVelocity = 2.f;  // Initial vertical velocity
	float acceleration = 0.01f; // Acceleration factor
	float HORIZONTAL_ACCELERATION = 0.f;
}

int main() try
{
	// Initialize GLFW
	if (GLFW_TRUE != glfwInit())
	{
		char const* msg = nullptr;
		int ecode = glfwGetError(&msg);
		throw Error("glfwInit() failed with '%s' (%d)", msg, ecode);
	}

	// Ensure that we call glfwTerminate() at the end of the program.
	GLFWCleanupHelper cleanupHelper;

	// Configure GLFW and create window
	glfwSetErrorCallback(&glfw_callback_error_);

	glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_TRUE);
	glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);

	//glfwWindowHint( GLFW_RESIZABLE, GLFW_FALSE );

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GLFW_DEPTH_BITS, 24);

#	if !defined(NDEBUG)
	// When building in debug mode, request an OpenGL debug context. This
	// enables additional debugging features. However, this can carry extra
	// overheads. We therefore do not do this for release builds.
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
#	endif // ~ !NDEBUG

	GLFWwindow* window = glfwCreateWindow(
		1280,
		720,
		kWindowTitle,
		nullptr, nullptr
	);

	if (!window)
	{
		char const* msg = nullptr;
		int ecode = glfwGetError(&msg);
		throw Error("glfwCreateWindow() failed with '%s' (%d)", msg, ecode);
	}

	GLFWWindowDeleter windowDeleter{ window };


	// Set up event handling
	// TODO: Additional event handling setup

	glfwSetKeyCallback(window, &glfw_callback_key_);
	glfwSetMouseButtonCallback(window, &glfw_callback_mouse_input_);
	glfwSetCursorPosCallback(window, &glfw_callback_mouse_);

	// Set up drawing stuff
	glfwMakeContextCurrent(window);
	glfwSwapInterval(1); // V-Sync is on.

	// Initialize GLAD
	// This will load the OpenGL API. We mustn't make any OpenGL calls before this!
	if (!gladLoadGLLoader((GLADloadproc)&glfwGetProcAddress))
		throw Error("gladLoaDGLLoader() failed - cannot load GL API!");

	std::printf("RENDERER %s\n", glGetString(GL_RENDERER));
	std::printf("VENDOR %s\n", glGetString(GL_VENDOR));
	std::printf("VERSION %s\n", glGetString(GL_VERSION));
	std::printf("SHADING_LANGUAGE_VERSION %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

	// Ddebug output
#	if !defined(NDEBUG)
	setup_gl_debug_output();
#	endif // ~ !NDEBUG

	// Global GL state
	OGL_CHECKPOINT_ALWAYS();

	// Setting OpenGL veribles
	glEnable(GL_FRAMEBUFFER_SRGB);
	//glEnable(GL_CULL_FACE);
	glClearColor(0.2f, 0.2f, 0.2f, 0.0f);
	glEnable(GL_DEPTH_TEST);

	OGL_CHECKPOINT_ALWAYS();
	#ifdef ENABLE_MEASUREMENTS
		GLuint queryIDs[6];
		glGenQueries(6, queryIDs);
		std::vector<uint64_t> timestamps(6);
		std::chrono::high_resolution_clock::time_point cpuStart, cpuEnd;

		// Variables for frame-to-frame time measurement
		auto previousFrameTime = std::chrono::high_resolution_clock::now();
	#endif

	// Get actual framebuffer size.
	// This can be different from the window size, as standard window
	// decorations (title bar, borders, ...) may be included in the window size
	// but not be part of the drawable surface area.
	int iwidth, iheight;



	glfwGetFramebufferSize(window, &iwidth, &iheight);

	glViewport(0, 0, iwidth, iheight);



	// Other initialization & loading
	OGL_CHECKPOINT_ALWAYS();
	
	// Load the shader programs
	// Default shader program for objects without textures
	ShaderProgram default_shader_program({
		{ GL_VERTEX_SHADER, "assets/cw2/default.vert" },
		{ GL_FRAGMENT_SHADER, "assets/cw2/default.frag" }
		});

	// Shader program for textured objects
	ShaderProgram texture_shader_program({
		{ GL_VERTEX_SHADER, "assets/cw2/texture.vert" },
		{ GL_FRAGMENT_SHADER, "assets/cw2/texture.frag" }
		});

	ShaderProgram text_shader_program({
	{ GL_VERTEX_SHADER, "assets/cw2/text.vert" },
	{ GL_FRAGMENT_SHADER, "assets/cw2/text.frag" }
		});

	ShaderProgram ui_shader_program({
{ GL_VERTEX_SHADER, "assets/cw2/ui.vert" },
{ GL_FRAGMENT_SHADER, "assets/cw2/ui.frag" }
		});

	// Shader program for textured objects
	ShaderProgram partical_shader_program({
		{ GL_VERTEX_SHADER, "assets/cw2/particle.vert" },
		{ GL_FRAGMENT_SHADER, "assets/cw2/particle.frag" }
		});

	OGL_CHECKPOINT_ALWAYS();

	// Load the font file
	TextHandler textHandler("assets/cw2/DroidSansMonoDotted.png", "assets/cw2/DroidSansMonoDotted.fnt");


	// Origin Axis Object
	Object rootObject(Vec3f{ 0.f, 0.f, 0.f }, Vec3f{ 0.f,0.f,0.f });
	rootObject.set_scale(Vec3f{ 1.f, 1.f, 1.f });
	// X axis
	Object xCylinder(Vec3f{ 0.f, 0.f, 0.f }, Vec3f{ 0.f,0.f,0.f });
	xCylinder.add_mesh(make_cylinder(true, 16, { 0.f, 0.f, 0.f }, 2.f, .1f));
	rootObject.add_Object(&xCylinder);
	Object xArrowHead(Vec3f{ 2.f, 0.f, 0.f }, Vec3f{ 0.f,0.f,0.f });
	xArrowHead.add_mesh(make_cone(true, 16, { 1.f, 0.f, 0.f }, .5f, .2f));
	xCylinder.add_Object(&xArrowHead);
	// Y axis
	Object yCylinder(Vec3f{ 0.f, 0.f, 0.f }, Vec3f{ 0.f,0.f,90.f });
	yCylinder.add_mesh(make_cylinder(true, 16, { 0.f, 0.f, 0.f }, 2.f, .1f));
	rootObject.add_Object(&yCylinder);
	Object yArrowHead(Vec3f{ 2.f, 0.f, 0.f }, Vec3f{ 0.f,0.f,0.f });
	yArrowHead.add_mesh(make_cone(true, 16, { 0.f, 1.f, 0.f }, .5f, .2f));
	yCylinder.add_Object(&yArrowHead);
	// Z axis
	Object zCylinder(Vec3f{ 0.f, 0.f, 0.f }, Vec3f{ 0.f, 90.f,0.f });
	zCylinder.add_mesh(make_cylinder(true, 16, { 0.f, 0.f, 0.f }, 2.f, .1f));
	rootObject.add_Object(&zCylinder);
	Object zArrowHead(Vec3f{ 2.f, 0.f, 0.f }, Vec3f{ 0.f,0.f,0.f });
	zArrowHead.add_mesh(make_cone(true, 16, { 0.f, 0.f, 1.f }, .5f, .2f));
	zCylinder.add_Object(&zArrowHead);
	// Generate mesh
	rootObject.set_scale(Vec3f(0.1f, 0.1f, 0.1f));

	rootObject.generate_mesh(); // Ensure this function binds the necessary VBOs and sets up vertex attributes

	// Load Terrain Object
	Object terrainObject(Vec3f{ 0.f, 0.f, 0.f }, Vec3f{ 0.f,0.f,0.f });
	terrainObject.add_mesh(load_wavefront_obj("assets/cw2/langerso.obj"));
	terrainObject.set_scale(Vec3f{ 1.f, 1.f, 1.f });
	terrainObject.set_material(Material(0.1f, 0.9f, 0.2f, 0.2f, Vec3f{ 0.f, 0.f, 0.f }));
	terrainObject.generate_mesh_textured(); // Ensure this function binds the necessary VBOs and sets up vertex attributes

	// Load the texture from file
	GLuint terrainTexture = load_texture_2d("assets/cw2/L3211E-4k.jpg");

	//load launchpad object
	Object launchpadObject(Vec3f{ 0.f, 0.f, 0.f }, Vec3f{ 0.f,0.f,0.f });
	launchpadObject.add_mesh(load_wavefront_obj("assets/cw2/landingpad.obj"));
	launchpadObject.set_scale(Vec3f{ 1.f, 1.f, 1.f });
	launchpadObject.generate_mesh();

	Vec3f launchpadPosition1{ 1.1f, 0.f, 4.f }; // launchpad 1 position
	Vec3f launchpadPosition2{ -6.f, 0.f, -5.f }; // launchpad 2 position

	// Rocket material
	Material materialRocket = Material(0.1f, 0.9f, 0.9f, 1.f, Vec3f{ 0.f, 0.f, 0.f });

	Object rocket(Vec3f{ 0.f, 0.f, 0.f }, Vec3f{ 0.f, 0.f, 0.f });

	// Create the main body of the rocket (cylinder)
	Object body(Vec3f{ 0.f, 0.f, 0.f }, Vec3f{ 0.f, 0.f, 90.f });
	body.add_mesh(make_cylinder(true, 32, { 0.8f, 0.8f, 0.8f }, 3.f, 0.25f));
	body.set_material(materialRocket);
	rocket.add_Object(&body);

	// Create the cone on top of the cylinder
	Object cone(Vec3f{ 0.f, 3.f, 0.f }, Vec3f{ 0.f, 0.f, 90.f });
	cone.add_mesh(make_cone(true, 32, { 0.8f, 0.8f, 0.8f }, 1.f, 0.25f));
	cone.set_material(materialRocket);
	rocket.add_Object(&cone);

	// Create the fins of the rocket (triangular prisms)
	Object fin1(Vec3f{ 0.25f, 0.f, 0.f }, Vec3f{ 0.f, 0.f, 0.f });
	fin1.add_mesh(make_triangular_prism(true, { 0.8f, 0.8f, 0.8f }, 0.05f, 0.2f, 2.f));
	fin1.set_material(materialRocket);
	rocket.add_Object(&fin1);

	Object fin2(Vec3f{ -0.25f, 0.f, 0.f }, Vec3f{ 0.f, 180.f, 0.f });
	fin2.add_mesh(make_triangular_prism(true, { 0.8f, 0.8f, 0.8f }, 0.05f, 0.2f, 2.f));
	fin2.set_material(materialRocket);
	rocket.add_Object(&fin2);

	Object fin3(Vec3f{ 0.f, 0.f, 0.25f }, Vec3f{ 0.f, 270.f, 0.f });
	fin3.add_mesh(make_triangular_prism(true, { 0.8f, 0.8f, 0.8f }, 0.05f, 0.2f, 2.f));
	fin3.set_material(materialRocket);
	rocket.add_Object(&fin3);

	Object fin4(Vec3f{ 0.f, 0.f, -0.25f }, Vec3f{ 0.f, 90.f, 0.f });
	fin4.add_mesh(make_triangular_prism(true, { 0.8f, 0.8f, 0.8f }, 0.05f, 0.2f, 2.f));
	fin4.set_material(materialRocket);
	rocket.add_Object(&fin4);

    // Create the cone at the bottom of the cylinder

    Object bottomCone(Vec3f{ 0.f, -0.3f, 0.f }, Vec3f{ 0.f, 0.f, 90.f });
    bottomCone.add_mesh(make_cone(true, 32, { 0.8f, 0.8f, 0.8f }, 0.6f, 0.25f));
	bottomCone.set_material(Material(0.1f, 0.9f, 0.9f, 1.f, Vec3f{ 0.f, 0.f, 0.f }));

	ParticleSystem rocketParticleSystem(2000, (char*)"assets/cw2/fire.png", partical_shader_program.programId(), 0.1f, 5.f, Vec3f{0.f, -1.f, 0.f});

	rocket.add_Object(&bottomCone);

	rocket.generate_mesh();

	// Set up the lights
	Light lights[3] = {
		Light(Vec3f{ 5.f, 0.f, 0.f }, Vec3f{ 1.f, 0.f, 0.f }, 1.f),
		Light(Vec3f{ -5.f, 0.f, 0.f }, Vec3f{ 0.f, 1.f, 0.f }, 1.f),
		Light(Vec3f{ 0.f, 0.f, 5.f }, Vec3f{ 0.f, 0.f, 1.f }, 1.f)
	};

	Word startButton = textHandler.generateText("Start", 1.0, Vec4f{ 0.f, 0.f, 0.f, 1.f });
	Button startButtonObject(Vec2f{ 200.f, 50.f }, Vec4f{ 0.5f, 0.5f, 0.5f, 1.f }, &startButton);

	Word restButton = textHandler.generateText("Rest", 1.0, Vec4f{ 0.f, 0.f, 0.f, 1.f });
	Button restButtonObject(Vec2f{ 200.f, 50.f }, Vec4f{ 0.5f, 0.5f, 0.5f, 1.f }, &restButton);


	// Animation state
	auto last = Clock::now();

    // Main loop
    while( !glfwWindowShouldClose( window ) )
    {
		#ifdef ENABLE_MEASUREMENTS
				cpuStart = std::chrono::high_resolution_clock::now();
				glQueryCounter(queryIDs[0], GL_TIMESTAMP);
		#endif
		inputHandler.update();
		// Let GLFW process events
		glfwPollEvents();
					
		// Check if window was resized.
		float fbwidth, fbheight;
		{
			int nwidth, nheight;
			glfwGetFramebufferSize( window, &nwidth, &nheight );

			fbwidth = float(nwidth);
			fbheight = float(nheight);

			if( 0 == nwidth || 0 == nheight )
			{
				// Window minimized? Pause until it is unminimized.
				// This is a bit of a hack.
				do
				{
					glfwWaitEvents();
					glfwGetFramebufferSize( window, &nwidth, &nheight );
				} while( 0 == nwidth || 0 == nheight );
			}

		}

		inputHandler.setWindowSize(fbwidth, fbheight);

		// Set up buttons
		startButton = textHandler.generateText("Start", 1.0, Vec4f{ 0.f, 0.f, 0.f, 1.f });
		if (!isPaused && isAnimating) {
			startButton = textHandler.generateText("Pause", 1.0, Vec4f{ 0.f, 0.f, 0.f, 1.f });
		}

		restButton = textHandler.generateText("Rest", 1.0, Vec4f{ 0.f, 0.f, 0.f, 1.f });

		// Update buttons
		startButtonObject.update(&inputHandler);
		restButtonObject.update(&inputHandler);

		// Update Alititude Text
		Word altitudeText = textHandler.generateText("Altitude: " + std::to_string((RocketPosition - initialRocketPosition).y), 0.7, Vec4f{ .0f, .0f, .0f, 1.f });

		// Update state
		auto const now = Clock::now();
		float deltaTime = std::chrono::duration_cast<Secondsf>(now - last).count();
		last = now;


        // Update rocket position and velocity
        if (isAnimating && !isPaused) {
			
			if (RocketPosition.y > 2.5f) {
				HORIZONTAL_ACCELERATION = 0.005f;
			}
			// Exponentially increase the vertical and horizontal velocities over time
			verticalVelocity += acceleration;
			horizontalVelocity += HORIZONTAL_ACCELERATION;

			// Apply velocity updates to rocket velocity
			rocketVelocity.y = verticalVelocity;
			rocketVelocity.x = horizontalVelocity;

			// Update position based on velocity
			RocketPosition += rocketVelocity * deltaTime;

			// Calculate rocket direction (normalize to avoid scaling issues)
			Vec3f rocketDirection = normalize(rocketVelocity);

			float roll = atan2(rocketDirection.x, rocketDirection.y);
			float rollInDegrees = -roll * (180.0f / std::numbers::pi_v<float>);
			rocket.set_rotation(Vec3f{ 0.f, 0.f, rollInDegrees });
        }


		// Update Camera Pos
		fitstPersonCamera.updateKeyboard(window, deltaTime, &inputHandler);
		fitstPersonCamera.updateMousePos(window, deltaTime, &inputHandler);
		fitstPersonCamera.updateMouseInput(window, deltaTime, &inputHandler);

		thirdPersonCamera.set_position(rocket.get_position() + Vec3f{ 0.f, 1.f, 3.f });

		// Draw scene
					
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		Vec3f globalLightDir = normalize(Vec3f{ -1.f, 1.f, 0.5f });

		// Animation controls
		if (inputHandler.isKeyPressed(GLFW_KEY_F) || startButtonObject.isClicked())
		{
			if (isAnimating)
			{
				isPaused = !isPaused;
			}
			else
			{
				isAnimating = true;
				isPaused = false;
			}
		}

		if (inputHandler.isKeyPressed(GLFW_KEY_R) || restButtonObject.isClicked())
		{
			isAnimating = false;
			isPaused = false;
			RocketPosition = initialRocketPosition;
			rocket.set_rotation(Vec3f{ 0.f, 0.f, 0.f });
			rocketVelocity = InitialVelocity;
			horizontalVelocity = 0.f; // Initial horizontal velocity in x direction
			verticalVelocity = 2.f;  // Initial vertical velocity
			acceleration = 0.01f; // Acceleration factor
			HORIZONTAL_ACCELERATION = 0.f;
		}

		// Update screen settings
		if (inputHandler.isKeyHeld(GLFW_KEY_LEFT_SHIFT)) {
			if (inputHandler.isKeyPressed(GLFW_KEY_C)) {
				switch (rightCameraMode)
				{
				case TRACKING:
					rightCameraMode = FIRST_PERSON;
					break;
				case THIRD_PERSON:
					rightCameraMode = TRACKING;
					break;
				case FIRST_PERSON:
					rightCameraMode = THIRD_PERSON;
					break;
				default:
					break;
				}
			}
		}
		else {
			if (inputHandler.isKeyPressed(GLFW_KEY_C)) {
				switch (leftCameraMode)
				{
				case TRACKING:
					leftCameraMode = FIRST_PERSON;
					break;
				case THIRD_PERSON:
					leftCameraMode = TRACKING;
					break;
				case FIRST_PERSON:
					leftCameraMode = THIRD_PERSON;
					break;
				default:
					break;
				}
			}
		}

		if (inputHandler.isKeyPressed(GLFW_KEY_V)) {
			splitScreen = !splitScreen;
		}

		// Update particla system

		// In your main loop, before drawing the objects, update the point light uniforms.
		float localWidth = fbwidth;
		if (splitScreen) {
			if (leftCameraMode == FIRST_PERSON || rightCameraMode == FIRST_PERSON) {
				fitstPersonCamera.set_movement_controls(true);
			}
			else {
				fitstPersonCamera.set_movement_controls(false);
			}

			localWidth = fbwidth / 2;
			// Draw right camera
			glViewport((GLsizei)fbwidth / 2, 0, (GLsizei)fbwidth/2, (GLsizei)fbheight);

			Camera rightCamera = fitstPersonCamera;
			Mat44f rightCameraProjection = rightCamera.get_projection(localWidth, fbheight);

			switch (rightCameraMode)
			{
			case TRACKING:
				rightCamera = trackingCamera;
				rightCameraProjection = rightCamera.get_look_at(localWidth, fbheight, rocket.get_position());
				break;
			case THIRD_PERSON:
				rightCamera = thirdPersonCamera;
				rightCameraProjection = rightCamera.get_projection(localWidth, fbheight);
				break;
			case FIRST_PERSON:
				rightCamera = fitstPersonCamera;
				rightCameraProjection = rightCamera.get_projection(localWidth, fbheight);
				break;
			}


			rootObject.draw(kIdentity44f, rightCameraProjection, rightCamera, default_shader_program.programId(), globalLightDir, lights);
			terrainObject.draw_textured(kIdentity44f, rightCameraProjection, rightCamera, texture_shader_program.programId(), terrainTexture, globalLightDir, lights);

			// Draw launchpad instances
			launchpadObject.set_position(launchpadPosition1);
			launchpadObject.draw(kIdentity44f, rightCameraProjection, rightCamera, default_shader_program.programId(), globalLightDir, lights);

			launchpadObject.set_position(launchpadPosition2);
			launchpadObject.draw(kIdentity44f, rightCameraProjection, rightCamera, default_shader_program.programId(), globalLightDir, lights);

			rocket.set_position(RocketPosition);
			rocket.draw(kIdentity44f, rightCameraProjection, rightCamera, default_shader_program.programId(), globalLightDir, lights);

			rocketParticleSystem.update(deltaTime, rightCamera);
			rocketParticleSystem.render(kIdentity44f, rightCameraProjection, rightCamera, partical_shader_program.programId(), globalLightDir, lights);


			// Draw left camera
			glViewport(0, 0, (GLsizei)fbwidth/2, (GLsizei)fbheight);
		}
		else {
			// Draw full screen
			glViewport(0, 0, (GLsizei)fbwidth, (GLsizei)fbheight);

			if (leftCameraMode == FIRST_PERSON) {
				fitstPersonCamera.set_movement_controls(true);
			}
			else {
				fitstPersonCamera.set_movement_controls(false);
			}
		}

		Camera leftCamera = fitstPersonCamera;
		Mat44f leftCameraProjection = leftCamera.get_projection(localWidth, fbheight);

		switch (leftCameraMode)
		{
		case TRACKING:
			leftCamera = trackingCamera;
			leftCameraProjection = leftCamera.get_look_at(localWidth, fbheight, rocket.get_position());
			break;
		case THIRD_PERSON:
			leftCamera = thirdPersonCamera;
			leftCameraProjection = leftCamera.get_projection(localWidth, fbheight);
			break;
		case FIRST_PERSON:
			leftCamera = fitstPersonCamera;
			leftCameraProjection = leftCamera.get_projection(localWidth, fbheight);
			break;
		}
		#ifdef ENABLE_MEASUREMENTS
				glQueryCounter(queryIDs[1], GL_TIMESTAMP);
		#endif
		rootObject.draw(kIdentity44f, leftCameraProjection, leftCamera, default_shader_program.programId(), globalLightDir, lights);
		terrainObject.draw_textured(kIdentity44f, leftCameraProjection, leftCamera, texture_shader_program.programId(), terrainTexture, globalLightDir, lights);
		#ifdef ENABLE_MEASUREMENTS
				glQueryCounter(queryIDs[2], GL_TIMESTAMP);
		#endif
		// Draw launchpad instances
		launchpadObject.set_position(launchpadPosition1);
		launchpadObject.draw(kIdentity44f, leftCameraProjection, leftCamera, default_shader_program.programId(), globalLightDir, lights);

		launchpadObject.set_position(launchpadPosition2);
		launchpadObject.draw(kIdentity44f, leftCameraProjection, leftCamera, default_shader_program.programId(), globalLightDir, lights);
		#ifdef ENABLE_MEASUREMENTS
				glQueryCounter(queryIDs[3], GL_TIMESTAMP);
		#endif
        rocket.set_position(RocketPosition);
        rocket.draw(kIdentity44f, leftCameraProjection, leftCamera, default_shader_program.programId(), globalLightDir, lights);
		#ifdef ENABLE_MEASUREMENTS
				glQueryCounter(queryIDs[4], GL_TIMESTAMP);
		#endif

		rocketParticleSystem.set_position(RocketPosition);
		rocketParticleSystem.set_rotation(rocket.get_rotation());
		rocketParticleSystem.update(deltaTime, leftCamera);
		rocketParticleSystem.render(kIdentity44f, leftCameraProjection, leftCamera, partical_shader_program.programId(), globalLightDir, lights);

		rocket.set_position(RocketPosition);
		rocket.draw(kIdentity44f, leftCameraProjection, leftCamera, default_shader_program.programId(), globalLightDir, lights);

		// Reset the viewport
		// Draw the UI
		glViewport(0, 0, (GLsizei)fbwidth, (GLsizei)fbheight);

		textHandler.renderText(altitudeText, 10, fbheight - 40, fbwidth, fbheight, text_shader_program.programId());

		startButtonObject.render(fbwidth/2 - 210, fbheight - 60, fbwidth, fbheight, ui_shader_program.programId(), text_shader_program.programId(), &textHandler);
		restButtonObject.render(fbwidth / 2 + 10, fbheight  - 60, fbwidth, fbheight, ui_shader_program.programId(), text_shader_program.programId(), &textHandler);


#ifdef ENABLE_MEASUREMENTS
		glQueryCounter(queryIDs[4], GL_TIMESTAMP);
#endif
		//TODO: draw frame

		OGL_CHECKPOINT_DEBUG();
		#ifdef ENABLE_MEASUREMENTS
				glQueryCounter(queryIDs[5], GL_TIMESTAMP);
				cpuEnd = std::chrono::high_resolution_clock::now();
		#endif
		#ifdef ENABLE_MEASUREMENTS
				// Get timestamps
						auto frameToFrameTime = std::chrono::duration_cast<std::chrono::nanoseconds>(cpuEnd - previousFrameTime).count();
						previousFrameTime = cpuEnd;
							for (int i = 0; i < 6; ++i) {
							glGetQueryObjectui64v(queryIDs[i], GL_QUERY_RESULT, &timestamps[i]);
						}
						auto cpuDuration = std::chrono::duration_cast<std::chrono::nanoseconds>(cpuEnd - cpuStart).count();
						std::printf("CPU Time: %lld nanoseconds\n", cpuDuration);
						std::printf("Full Rendering Time: %llu nanoseconds\n", timestamps[5] - timestamps[0]);
						std::printf("Section 1.2 Time: %llu nanoseconds\n", timestamps[2] - timestamps[1]);
						std::printf("Section 1.4 Time: %llu nanoseconds\n", timestamps[3] - timestamps[2]);
						std::printf("Section 1.5 Time: %llu nanoseconds\n", timestamps[4] - timestamps[3]);
						std::printf("Frame-to-Frame Time: %llu nanoseconds\n", frameToFrameTime);
		#endif

		// Display results
		glfwSwapBuffers( window );

		// Clear the buffers
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

	// Cleanup.
	//TODO: additional cleanup

	return 0;
}
catch( std::exception const& eErr )
{
	std::fprintf( stderr, "Top-level Exception (%s):\n", typeid(eErr).name() );
	std::fprintf( stderr, "%s\n", eErr.what() );
	std::fprintf( stderr, "Bye.\n" );
	return 1;
}


namespace
{
	

	void glfw_callback_error_( int aErrNum, char const* aErrDesc )
	{
		std::fprintf( stderr, "GLFW error: %s (%d)\n", aErrDesc, aErrNum );
	}

	void glfw_callback_key_( GLFWwindow* aWindow, int aKey, int, int aAction, int )
	{
		if (GLFW_KEY_ESCAPE == aKey && GLFW_PRESS == aAction)
		{
			glfwSetWindowShouldClose(aWindow, GLFW_TRUE);
			return;
		}

		inputHandler.handleKeyInputEvent(aWindow, aKey, aAction);
	}

	

	void glfw_callback_mouse_(GLFWwindow* window, double xpos, double ypos) {
		inputHandler.handleMouseMoveInputEvent(window, xpos, ypos);
	}

	void glfw_callback_mouse_input_(GLFWwindow* aWindow, int aKey, int aAction, int)
	{
		inputHandler.handleMouseInputEvent(aWindow, aKey, aAction);
	}

}

namespace
{
	GLFWCleanupHelper::~GLFWCleanupHelper()
	{
		glfwTerminate();
	}

	GLFWWindowDeleter::~GLFWWindowDeleter()
	{
		if( window )
			glfwDestroyWindow( window );
	}
}
