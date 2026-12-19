/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMatrix4.h"
#include "OgrePrerequisites.h"

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H
#include "pluginglueOGRENEXT_COgreNextInstanceCell.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Many static instances of one mesh, such as grass and dense foliage: they are divided by their places into cells (COgreNextInstanceCell) of at most
 *  CellSize instances. Use from the thread that renders. The scene manager has to be there until Clear()
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextInstanceField
{
    public:

    enum EDefaults
    {
        CellSize = 64
    };

    typedef COgreNextInstanceCell::TMatrixVector        TMatrixVector;
    typedef GUCEF::vector< Ogre::HlmsDatablock* >       TDatablockVector;

    COgreNextInstanceField( void );

    ~COgreNextInstanceField();

    /** Whether the instances of a mesh with these materials, NULL for that of the mesh, can be a field */
    static bool IsSuitable( const Ogre::Mesh& mesh, const TDatablockVector& datablocks );

    /** Adds instances at places in the world. 'visibleTo' is the distance from the camera beyond which a cell is not drawn, 0 for none. 'record' is that of the
     *  object data with the range where they fade, 0 for none; it stays the caller's. False with the reason; nothing is added then */
    bool Add( Ogre::SceneManager& sceneManager, const Ogre::MeshPtr& mesh, const TDatablockVector& datablocks, const TMatrixVector& transforms, bool castShadows, Float32 visibleTo, UInt32 record, CORE::CString& problem );

    void Clear( void );

    void SetVisible( bool visible ) const;

    UInt32 GetCellCount( void ) const;

    UInt32 GetInstanceCount( void ) const;

    /** NULL when the index is out of range */
    COgreNextInstanceCell* GetCell( UInt32 index ) const;

    private:

    /** Orders the instances between 'begin' and 'end' in groups of near ones and makes a cell of each */
    void Divide( Ogre::SceneManager& sceneManager, const Ogre::MeshPtr& mesh, TMatrixVector& transforms, size_t begin, size_t end );

    COgreNextInstanceField( const COgreNextInstanceField& src );              /**< not implemented */
    COgreNextInstanceField& operator=( const COgreNextInstanceField& src );   /**< not implemented */

    private:

    GUCEF::vector< COgreNextInstanceCell* > m_cells;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H ? */
