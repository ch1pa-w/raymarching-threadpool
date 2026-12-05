#pragma once
#include <iostream>

class Error 
{
public:
    virtual const char* what() const = 0;
    virtual const char* type() const = 0;
    virtual ~Error() {}
};

class PresenterError : public Error 
{
protected:
    const char* msg;
public:
    explicit PresenterError(const char* m) : msg(m) {}
    const char* what() const override { return msg; }
    const char* type() const override { return "PresenterError"; }
};
    
class GlfwInitError : public PresenterError 
{
public:
    GlfwInitError() : PresenterError("Failed to initialize GLFW.") {}
    const char* type() const override { return "GlfwInitError"; }
};
    
class WindowCreationError : public PresenterError 
{
public:
    WindowCreationError() : PresenterError("Failed to create GLFW window.") {}
    const char* type() const override { return "WindowCreationError"; }
};
    
class GladLoadError : public PresenterError 
{
public:
    GladLoadError() : PresenterError("Failed to initialize GLAD/OpenGL context.") {}
    const char* type() const override { return "GladLoadError"; }
};


class ThreadPoolError : public Error 
{
protected:
    const char* msg;
public:
    explicit ThreadPoolError(const char* m) : msg(m) {}
    const char* what() const override { return msg; }
    const char* type() const override { return "ThreadPoolError"; }
};
    
class InvalidThreadCountError : public ThreadPoolError 
{
public:
    InvalidThreadCountError() : ThreadPoolError("Thread count must be greater than zero.") {}
    const char* type() const override { return "InvalidThreadCountError"; }
};

class AddingInStoppedPoolError : public ThreadPoolError 
{
public:
    AddingInStoppedPoolError() : ThreadPoolError("Cannot add task in a stopped ThreadPool.") {}
    const char* type() const override { return "AddingInStoppedPoolError"; }
};


class RenderError : public Error 
{
protected:
    const char* msg;
public:
    explicit RenderError(const char* m) : msg(m) {}
    const char* what() const override { return msg; }
    const char* type() const override { return "RenderError"; }
};
    
class InvalidRegionBoundsError : public RenderError 
{
public:
    InvalidRegionBoundsError() : RenderError("Invalid render region coordinates.") {}
    const char* type() const override { return "InvalidRegionBoundsError"; }
};
    
class EmptySceneRenderError : public RenderError 
{
public:
    EmptySceneRenderError() : RenderError("Rendering a scene with no objects.") {}
    const char* type() const override { return "EmptySceneRenderError"; }
};