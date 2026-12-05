/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWSECTION_H
#define GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWSECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreRenderable.h"
#include "OgreRenderOperation.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreMaterial.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { class MovableObject; }

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One batch of a debug draw layer: coloured vertices of one topology drawn with one material. The vertices are written
 *  straight into a dynamic hardware buffer that is kept and only replaced by a larger one when a frame needs more, so a
 *  section that has its size allocates nothing when it is written again (Ogre::ManualObject frees its temporary buffers
 *  at every end() and cannot do that).
 *
 *  Used by COgreDebugDrawLayer; not part of the interface of the module.
 */
class COgreDebugDrawSection : public Ogre::Renderable
{
    public:

    /** The layout of a vertex in the buffer */
    struct SVertex
    {
        float x;
        float y;
        float z;
        UInt8 rgba[ 4 ];
    };

    explicit COgreDebugDrawSection( const Ogre::MovableObject& owner );

    virtual ~COgreDebugDrawSection() GUCEF_VIRTUAL_OVERRIDE;

    void Setup( const Ogre::MaterialPtr& material, Ogre::RenderOperation::OperationType operationType, UInt16 priority );

    /**
     *  Locks room for 'vertexCount' vertices, which replace what the section holds; NULL for a count of 0. Every call that
     *  returns a pointer is followed by EndWrite(). 'bufferCreated' is set to true when a (larger) buffer had to be made
     */
    SVertex* BeginWrite( UInt32 vertexCount, bool& bufferCreated );

    void EndWrite( void );

    UInt32 GetVertexCount( void ) const;

    UInt32 GetVertexCapacity( void ) const;

    UInt16 GetPriority( void ) const;

    /*
     *  Ogre::Renderable
     */

    virtual const Ogre::MaterialPtr& getMaterial( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void getRenderOperation( Ogre::RenderOperation& op ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void getWorldTransforms( Ogre::Matrix4* xform ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Ogre::Real getSquaredViewDepth( const Ogre::Camera* camera ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const Ogre::LightList& getLights( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreDebugDrawSection( const COgreDebugDrawSection& src );
    COgreDebugDrawSection& operator=( const COgreDebugDrawSection& src );

    private:

    const Ogre::MovableObject& m_owner;
    Ogre::MaterialPtr m_material;
    Ogre::RenderOperation m_operation;
    Ogre::HardwareVertexBufferSharedPtr m_buffer;
    Ogre::LightList m_noLights;
    UInt32 m_capacity;
    UInt16 m_priority;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWSECTION_H ? */
