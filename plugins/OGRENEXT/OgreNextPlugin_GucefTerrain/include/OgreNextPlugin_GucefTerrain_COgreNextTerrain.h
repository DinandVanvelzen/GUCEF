/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAIN_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreCommon.h"
#include "OgreMesh2.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#include "OgreNextPlugin_GucefTerrain_CTerrainHeightField.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H
#include "OgreNextPlugin_GucefTerrain_CTerrainLevelGrid.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMATERIAL_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainMaterial.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMATERIAL_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMATERIAL_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#include "OgreNextPlugin_GucefTerrain_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H ? */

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
 *  A terrain in a scene: a grid that is finer near the camera, whose vertices take their heights from a picture. It is drawn with one mesh in a few
 *  instanced draws; what the camera or a light does not see is left out piece by piece.
 *
 *  The order: Create(), the textures and layers with GetMaterial(), Apply() of the material, and Update() before each frame.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_EXPORT_CPP COgreNextTerrain
{
    public:

    COgreNextTerrain( void );

    ~COgreNextTerrain();

    /** 'field' has its place and gives its heights away: it has nothing afterwards. 'pageQuads' is the side of a page with layers of its own, 'layerCount'
     *  the number of different layers. 'name' is that of the datablock and the start of the names of the textures.
     *  False with 'problem' when it cannot be made; nothing is left then */
    bool Create( Ogre::SceneManager& sceneManager, const CORE::CString& name, CTerrainHeightField& field, UInt32 pageQuads, UInt32 layerCount, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    COgreNextTerrainMaterial& GetMaterial( void );

    const CTerrainHeightField& GetHeights( void ) const;

    /** Gives the terrain a texture that goes with it */
    void OwnTexture( Ogre::TextureGpu* texture );

    /** Chooses the cells for the place of the camera. All views of the frame, shadow maps too, show the terrain as it is for this one */
    void Update( const Ogre::Camera& camera );

    /** How far a level reaches, see CTerrainLevelGrid */
    void SetRingFactor( UInt32 factor );

    /** Whether the terrain is in shadow maps. Its own shadow comes from COgreNextTerrainShadow */
    void SetCastShadows( bool castShadows );

    void SetVisible( bool isVisible );

    void SetRenderQueueGroup( UInt8 group );

    void SetVisibilityFlags( UInt32 flags );

    /** The cells of the last Update() */
    UInt32 GetCellCount( void ) const;

    private:

    typedef GUCEF::vector< Ogre::Item* >        TItemVector;
    typedef GUCEF::vector< Ogre::TextureGpu* >  TTextureVector;
    typedef GUCEF::vector< UInt32 >             TRecordVector;

    void CreatePatch( const CORE::CString& name );

    bool AddItem( void );

    void ApplySettings( Ogre::Item& item ) const;

    COgreNextTerrain( const COgreNextTerrain& src );              /**< not implemented */
    COgreNextTerrain& operator=( const COgreNextTerrain& src );   /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
    COgreNextHlmsPbs* m_hlms;
    Ogre::SceneNode* m_node;
    Ogre::MeshPtr m_patch;
    CORE::CString m_datablockName;
    CTerrainHeightField m_field;
    CTerrainLevelGrid m_grid;
    CTerrainLevelGrid::TCellVector m_cells;         /**< the cells that the items show */
    CTerrainLevelGrid::TCellVector m_nextCells;
    TItemVector m_items;
    TRecordVector m_records;
    TTextureVector m_textures;
    COgreNextTerrainMaterial m_material;
    bool m_castShadows;
    bool m_isVisible;
    UInt8 m_renderQueueGroup;
    UInt32 m_visibilityFlags;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAIN_H ? */
