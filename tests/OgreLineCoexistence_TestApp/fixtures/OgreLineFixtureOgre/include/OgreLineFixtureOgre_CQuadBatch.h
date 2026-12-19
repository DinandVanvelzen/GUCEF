/*
 *  OgreLineFixtureOgre: fixture plugin of the coexistence test, drives Ogre 1.x without Ogre types in its interface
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

#ifndef OGRELINEFIXTUREOGRE_CQUADBATCH_H
#define OGRELINEFIXTUREOGRE_CQUADBATCH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Ogre.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OGRELINEFIXTUREOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One quad in pixels of a render target, as hardware buffers in the vertex layout of the GUI material of guidriverOgre:
 *  position float2, colour four bytes, texture coordinate float2, 32-bit indices
 */
class CQuadBatch
{
    public:

    CQuadBatch( void );

    ~CQuadBatch();

    /** Makes the buffers of the quad; the ones of an earlier call go. The caller makes the Ogre line the owner of the context */
    bool Build( float x, float y, float width, float height, UInt8 r, UInt8 g, UInt8 b, UInt8 a );

    /** Lets go of the buffers */
    void Clear( void );

    bool IsBuilt( void ) const;

    const Ogre::RenderOperation& GetOperation( void ) const;

    private:

    CQuadBatch( const CQuadBatch& src );                /**< not implemented */
    CQuadBatch& operator=( const CQuadBatch& src );     /**< not implemented */

    private:

    Ogre::VertexData* m_vertexData;
    Ogre::IndexData* m_indexData;
    Ogre::RenderOperation m_operation;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* OGRELINEFIXTUREOGRE_CQUADBATCH_H ? */
