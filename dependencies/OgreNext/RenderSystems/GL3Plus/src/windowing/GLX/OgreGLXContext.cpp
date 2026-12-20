/*
  -----------------------------------------------------------------------------
  This source file is part of OGRE-Next
  (Object-oriented Graphics Rendering Engine)
  For the latest info, see http://www.ogre3d.org/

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

#include "OgreGL3PlusRenderSystem.h"

#include "OgreGLXContext.h"
#include "OgreGLXGLSupport.h"
#include "OgreGLXUtils.h"
#include "OgreLogManager.h"
#include "OgreRoot.h"

namespace Ogre
{
    GLXContext::GLXContext( GLXGLSupport *glsupport, ::GLXFBConfig fbconfig, ::GLXDrawable drawable,
                            ::GLXContext context ) :
        mDrawable( drawable ),
        mContext( 0 ),
        mFBConfig( fbconfig ),
        mGLSupport( glsupport ),
        mExternalContext( false )
    {
        GL3PlusRenderSystem *renderSystem =
            static_cast<GL3PlusRenderSystem *>( Root::getSingleton().getRenderSystem() );
        GLXContext *mainContext = static_cast<GLXContext *>( renderSystem->_getMainContext() );

        if( context )
        {
            mContext = context;
            mExternalContext = true;
        }
        else if( mainContext && mainContext->mContextOwner && mainContext->isCompatible( mFBConfig ) )
        {
            // DV edit: the windows use one native context, made current with the drawable of each.
            // Contexts share buffers, textures and programs but not vertex array and framebuffer
            // objects, of which the render system has one set for all windows
            mContextOwner = mainContext->mContextOwner;
            mContext = mContextOwner.get();
            if( mainContext->getInitialized() )
                setInitialized();
        }
        else
        {
            if( mainContext )
            {
                LogManager::getSingleton().logMessage(
                    "WARNING: The window cannot use the main context, which is an external one or has "
                    "another framebuffer configuration. It gets a context of its own, in which the vertex "
                    "array objects of the render system do not exist",
                    LML_CRITICAL );
            }
            createNativeContext( mainContext ? mainContext->mContext : 0 );
        }

        if( !mContext )
        {
            OGRE_EXCEPT( Exception::ERR_RENDERINGAPI_ERROR, "Unable to create a suitable GLXContext",
                         "GLXContext::GLXContext" );
        }
    }

    GLXContext::GLXContext( const GLXContext *shareWith ) :
        mDrawable( shareWith->mDrawable ),
        mContext( 0 ),
        mFBConfig( shareWith->mFBConfig ),
        mGLSupport( shareWith->mGLSupport ),
        mExternalContext( false )
    {
        createNativeContext( shareWith->mContext );
        if( !mContext )
        {
            OGRE_EXCEPT( Exception::ERR_RENDERINGAPI_ERROR, "Unable to create a suitable GLXContext",
                         "GLXContext::GLXContext" );
        }
    }

    GLXContext::GLXContext( const GLXContext *owner,
                            const std::shared_ptr<__GLXcontextRec> &nativeContext ) :
        mDrawable( None ),
        mContext( nativeContext.get() ),
        mFBConfig( owner->mFBConfig ),
        mGLSupport( owner->mGLSupport ),
        mExternalContext( false ),
        mContextOwner( nativeContext )
    {
    }

    void GLXContext::createNativeContext( ::GLXContext shareContext )
    {
        mContext = mGLSupport->createNewContext( mFBConfig, GLX_RGBA_TYPE, shareContext, GL_TRUE );
        if( mContext )
        {
            Display *display = mGLSupport->getGLDisplay();
            mContextOwner.reset( mContext, [display]( ::GLXContext nativeContext ) {
                glXDestroyContext( display, nativeContext );
            } );
        }
    }

    bool GLXContext::isCompatible( ::GLXFBConfig fbconfig ) const
    {
        int configId = 0, otherConfigId = 0;
        mGLSupport->getFBConfigAttrib( mFBConfig, GLX_FBCONFIG_ID, &configId );
        mGLSupport->getFBConfigAttrib( fbconfig, GLX_FBCONFIG_ID, &otherConfigId );
        return configId == otherConfigId;
    }

    GLXContext::~GLXContext()
    {
        GL3PlusRenderSystem *rs =
            static_cast<GL3PlusRenderSystem *>( Root::getSingleton().getRenderSystem() );

        rs->_unregisterContext( this );
    }

    void GLXContext::setCurrent() { glXMakeCurrent( mGLSupport->getGLDisplay(), mDrawable, mContext ); }

    void GLXContext::endCurrent() { glXMakeCurrent( mGLSupport->getGLDisplay(), None, None ); }

    GL3PlusContext *GLXContext::clone() const
    {
        // DV edit: a thread needs a native context of its own
        return new GLXContext( this );
    }

    GL3PlusContext *GLXContext::createResting() const
    {
        // DV edit: added. An OpenGL 3 context can be current without a drawable
        return mContextOwner ? new GLXContext( this, mContextOwner ) : 0;
    }
}  // namespace Ogre
