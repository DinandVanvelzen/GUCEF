/*
-----------------------------------------------------------------------------
This source file is part of OGRE
    (Object-oriented Graphics Rendering Engine)
For the latest info, see http://www.ogre3d.org/

Copyright (c) 2008 Renato Araujo Oliveira Filho <renatox@gmail.com>
Copyright (c) 2000-2014 Torus Knot Software Ltd

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
-----------------------------------------------------------------------------
*/
#include <cstring>

#include "OgreGLRenderSystemCommon.h"

#include "OgreEGLSupport.h"
#include "OgreEGLContext.h"

#include "OgreRoot.h"

#include "OgreLogManager.h"

extern "C" {
int gleswInit(void);
}

namespace Ogre {
    EGLContext::EGLContext(EGLDisplay eglDisplay,
                            const EGLSupport* glsupport,
                           ::EGLConfig glconfig,
                           ::EGLSurface drawable,
                           ::EGLContext external)
        : mGLSupport(glsupport),
          mContext(0),
          mExternalContext(false)
    {
        assert(drawable);
        GLRenderSystemCommon* renderSystem = static_cast<GLRenderSystemCommon*>(Root::getSingleton().getRenderSystem());
        EGLContext* mainContext = static_cast<EGLContext*>(renderSystem->_getMainContext());
        ::EGLContext shareContext = (::EGLContext) 0;

        if (mainContext)
        {
            shareContext = mainContext->mContext;
        }

        if (external)
        {
            mContext = external;
            mExternalContext = true;
        }

        _createInternalResources(eglDisplay, glconfig, drawable, shareContext);
    }

    EGLContext::~EGLContext()
    {
        GLRenderSystemCommon *rs =
            static_cast<GLRenderSystemCommon*>(Root::getSingleton().getRenderSystem());
        // DV edit: first, because the resting context shares the objects of this one
        try {
            rs->_unregisterContext(this);
        } catch(RenderingAPIException&) {
            // EGL_CHECK_ERROR might throw
            // just ignore as it will get logged anyway.
        }

        try {
            _destroyInternalResources();
        } catch(RenderingAPIException&) {
            // logged already
        }

        // DV edit: destroying the native context left none current, also when another window has the
        // current context of the render system
        if (GLContext* current = rs->_getCurrentContext())
        {
            try {
                current->setCurrent();
            } catch(RenderingAPIException&) {
                // logged already, and the next use of the context reports it again
            }
        }
    }
    
    void EGLContext::_createInternalResources(EGLDisplay eglDisplay, ::EGLConfig glconfig, ::EGLSurface drawable, ::EGLContext shareContext)
    {
        mDrawable = drawable;
        mConfig = glconfig;
        mEglDisplay = eglDisplay;
        
        if(!mExternalContext)
            mContext = mGLSupport->createNewContext(mEglDisplay, mConfig, shareContext);
        
        if (!mContext)
        {
            OGRE_EXCEPT(Exception::ERR_RENDERINGAPI_ERROR, "Unable to obtain an EGLContext");
        }

        setCurrent();
    }
    
#if OGRE_PLATFORM == OGRE_PLATFORM_ANDROID
    void EGLContext::_updateInternalResources(EGLDisplay eglDisplay, ::EGLConfig glconfig, ::EGLSurface drawable)
    {
        mDrawable = drawable;
        mConfig = glconfig;
        mEglDisplay = eglDisplay;

        setCurrent();

        // Initialise GL3W
        if (gleswInit())
            LogManager::getSingleton().logMessage("Failed to initialize GL3W");
    }
#endif

    void EGLContext::_destroyInternalResources()
    {
        endCurrent();

        if (!mExternalContext)
        {
            eglDestroyContext(mEglDisplay, mContext);
            EGL_CHECK_ERROR
        }

        mContext = NULL;
    }

    void EGLContext::setCurrent()
    {
        // DV edit: a context without a surface has the surface of no context
        if(eglGetCurrentSurface(EGL_DRAW) == mDrawable && eglGetCurrentContext() == mContext)
            return;

        EGLBoolean ret = eglMakeCurrent(mEglDisplay,
                                        mDrawable, mDrawable, mContext);
        EGL_CHECK_ERROR
        if (!ret)
        {
            OGRE_EXCEPT(Exception::ERR_RENDERINGAPI_ERROR, "Fail to make context current");
        }
    }

    void EGLContext::endCurrent()
    {
        eglMakeCurrent(mEglDisplay, 0, 0, 0);
        EGL_CHECK_ERROR
    }

    // DV edit: added
    EGLContext::EGLContext(const EGLContext& other, ::EGLContext native)
        : mConfig(other.mConfig),
          mGLSupport(other.mGLSupport),
          mDrawable(EGL_NO_SURFACE),
          mContext(native),
          mEglDisplay(other.mEglDisplay),
          mExternalContext(false)
    {
    }

    // DV edit: added
    GLContext* EGLContext::createResting() const
    {
        const char* extensions = eglQueryString(mEglDisplay, EGL_EXTENSIONS);
        if (!mContext || !extensions || !strstr(extensions, "EGL_KHR_surfaceless_context"))
            return 0;
        ::EGLContext native = mGLSupport->createNewContext(mEglDisplay, mConfig, mContext);
        return native ? new EGLContext(*this, native) : 0;
    }

    EGLSurface EGLContext::getDrawable() const
    {
        return mDrawable;
    }
}
