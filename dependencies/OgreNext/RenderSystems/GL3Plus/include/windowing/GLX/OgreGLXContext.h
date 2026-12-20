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
#ifndef __OgreGLXContext_H__
#define __OgreGLXContext_H__

#include "OgreGL3PlusContext.h"
#include "OgreGLXGLSupport.h"

#include <memory>

namespace Ogre
{
    class _OgrePrivate GLXContext final : public GL3PlusContext
    {
    public:
        GLXContext( GLXGLSupport *glsupport, ::GLXFBConfig fbconfig, ::GLXDrawable drawable,
                    ::GLXContext context = 0 );

        /// DV edit: whether a drawable with this configuration can use the native context of the
        /// other one
        bool isCompatible( ::GLXFBConfig fbconfig ) const;

        ~GLXContext() override;

        /// @copydoc GL3PlusContext::setCurrent
        void setCurrent() override;

        /// @copydoc GL3PlusContext::endCurrent
        void endCurrent() override;

        /// @copydoc GL3PlusContext::clone
        GL3PlusContext *clone() const override;

        /// @copydoc GL3PlusContext::createResting
        GL3PlusContext *createResting() const override;

        ::GLXFBConfig _getFbConfig() const { return mFBConfig; }

        ::GLXDrawable mDrawable;
        ::GLXContext  mContext;

    private:
        ::GLXFBConfig mFBConfig;
        GLXGLSupport *mGLSupport;
        bool          mExternalContext;

        /// DV edit: makes a native context of its own that shares its objects with the given one
        explicit GLXContext( const GLXContext *shareWith );

        /// DV edit: the owner of mContext, which the contexts of the windows share. The last one that
        /// lets go destroys the native context. Null for an external context
        std::shared_ptr<__GLXcontextRec> mContextOwner;

        /// DV edit: uses the native context without a drawable
        GLXContext( const GLXContext *owner, const std::shared_ptr<__GLXcontextRec> &nativeContext );

        void createNativeContext( ::GLXContext shareContext );
    };
}  // namespace Ogre

#endif
