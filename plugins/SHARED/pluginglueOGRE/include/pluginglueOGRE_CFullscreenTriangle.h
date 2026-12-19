/*
 *  pluginglueOGRE: one triangle that covers a render target, for the passes that fill a texture
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H
#define GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#include "OgreRenderOperation.h"
#include "OgreMatrix4.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {
class Pass;
class SceneManager;
class VertexData;
class Viewport;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One triangle that covers the clip space square: the positions ( -1, -1, 0 ), ( 3, -1, 0 ), ( -1, 3, 0 ) with the
 *  texture coordinates ( 0, 1 ), ( 2, 1 ), ( 0, -1 ) in set 0, so the square has ( 0, 0 ) at its top left corner. The
 *  vertex programs of the passes take the position as the clip space position. Draw() renders a pass with it into a
 *  viewport through SceneManager::manualRender(), outside the render loop (it begins and ends a frame of the render
 *  system), for the passes that fill look up tables and cube faces.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CFullscreenTriangle
{
    public:

    CFullscreenTriangle( void );

    ~CFullscreenTriangle();

    /** Makes the vertex buffer; needs a render system */
    bool Create( CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /** The render operation of the triangle; empty before Create() */
    void GetRenderOperation( Ogre::RenderOperation& op ) const;

    /** Renders 'pass' over the whole of 'viewport' with identity matrices; false with 'problem' when it cannot */
    bool Draw( Ogre::SceneManager& sceneManager, Ogre::Pass& pass, Ogre::Viewport& viewport, CORE::CString& problem );

    /** Renders 'pass' over the whole of 'viewport' with the view and projection matrices the auto constants of the pass get */
    bool Draw( Ogre::SceneManager& sceneManager ,
               Ogre::Pass& pass                 ,
               Ogre::Viewport& viewport         ,
               const Ogre::Affine3& view        ,
               const Ogre::Matrix4& projection  ,
               CORE::CString& problem           );

    private:

    CFullscreenTriangle( const CFullscreenTriangle& src );              /**< not implemented */
    CFullscreenTriangle& operator=( const CFullscreenTriangle& src );   /**< not implemented */

    Ogre::VertexData* m_vertexData;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H ? */
