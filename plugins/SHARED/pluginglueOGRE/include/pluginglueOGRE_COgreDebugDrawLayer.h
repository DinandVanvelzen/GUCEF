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

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWLAYER_H
#define GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMovableObject.h"
#include "OgreAxisAlignedBox.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWSECTION_H
#include "pluginglueOGRE_COgreDebugDrawSection.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWSECTION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWSECTION_H ? */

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
 *  The movable object of one layer of a debug draw list: a fixed set of sections that are queued in the order of their
 *  priorities. Scene queries do not find it and it casts no shadows.
 *
 *  Used by COgreDebugDrawRenderer; not part of the interface of the module.
 */
class COgreDebugDrawLayer : public Ogre::MovableObject
{
    public:

    enum { SectionCount = 9 };

    explicit COgreDebugDrawLayer( const Ogre::String& name );

    virtual ~COgreDebugDrawLayer() GUCEF_VIRTUAL_OVERRIDE;

    COgreDebugDrawSection& GetSection( UInt32 index );

    const COgreDebugDrawSection& GetSection( UInt32 index ) const;

    UInt32 GetVertexCount( void ) const;

    /** The box around the vertices, in the space of the node; tells the node when it changed */
    void SetBounds( const Ogre::AxisAlignedBox& box );

    /*
     *  Ogre::MovableObject
     */

    virtual const Ogre::String& getMovableType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const Ogre::AxisAlignedBox& getBoundingBox( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Ogre::Real getBoundingRadius( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void _updateRenderQueue( Ogre::RenderQueue* queue ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreDebugDrawLayer( const COgreDebugDrawLayer& src );
    COgreDebugDrawLayer& operator=( const COgreDebugDrawLayer& src );

    private:

    COgreDebugDrawSection* m_sections[ SectionCount ];
    Ogre::AxisAlignedBox m_box;
    Ogre::Real m_radius;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWLAYER_H ? */
