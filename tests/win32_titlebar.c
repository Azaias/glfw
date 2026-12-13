#define GLFW_INCLUDE_NONE
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include <stdio.h>
#include <stdlib.h>

static int hits;

static void hitTest(GLFWwindow* window, int xpos, int ypos, int* hit)
{
    hits++;
    *hit = GLFW_TRUE;
}

int main(void)
{
    GLFWwindow* window;
    HWND handle;
    POINT point = { 100, 100 };
    int failed = 0;

    if (!glfwInit())
        return EXIT_FAILURE;

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    glfwWindowHint(GLFW_TITLEBAR, GLFW_FALSE);
    window = glfwCreateWindow(320, 240, "Title bar test", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return EXIT_FAILURE;
    }

    handle = glfwGetWin32Window(window);
    glfwSetTitlebarHitTestCallback(window, hitTest);
    if (!ClientToScreen(handle, &point) ||
        SendMessageW(handle, WM_NCHITTEST, 0, MAKELPARAM(point.x, point.y)) != HTCAPTION ||
        hits != 1)
    {
        fprintf(stderr, "Client hit test did not return the custom caption\n");
        failed = 1;
    }

    hits = 0;
    if (SendMessageW(handle, WM_ACTIVATE, WA_INACTIVE, 0) != 0 || hits != 0)
    {
        fprintf(stderr, "Deactivation fell through to hit testing\n");
        failed = 1;
    }

    glfwSetWindowAttrib(window, GLFW_DECORATED, GLFW_FALSE);
    glfwSetWindowAttrib(window, GLFW_DECORATED, GLFW_TRUE);
    if (glfwGetWindowAttrib(window, GLFW_TITLEBAR) != GLFW_FALSE)
    {
        fprintf(stderr, "Changing decorations also changed the title bar\n");
        failed = 1;
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
