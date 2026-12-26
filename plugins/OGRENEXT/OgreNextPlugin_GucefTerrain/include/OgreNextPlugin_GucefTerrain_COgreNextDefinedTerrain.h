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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreCommon.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAIN_H
#include "pluginglueOGRENEXT_CIOgreNextTerrain.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAIN_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAIN_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAIN_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrain.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAIN_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAIN_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainGraphs.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINSHADOW_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainShadow.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINSHADOW_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINSHADOW_H ? */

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
 *  A terrain made of a CTerrainDefinition: all of its pages are one COgreNextTerrain, with the pictures and graphs of the layers, the weights and holes of
 *  the pages, and the shadow of the ground for the first directional light of the scene.
 *
 *  What a definition can have and this leaves out, which GetProblems() names: more than COgreNextTerrainMaterial::MaxPageLayers layers on a page, and graphs
 *  with more textures than there are free slots. The pictures of the pages for the mesh terrain of the other line ('composite') and the settings of its
 *  levels of detail are not needed. The grass is no part of the ground.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_EXPORT_CPP COgreNextDefinedTerrain : public CIOgreNextTerrain
{
    public:

    COgreNextDefinedTerrain( void );

    virtual ~COgreNextDefinedTerrain();

    /** 'origin' is the corner with the smallest column and row. False with 'problem' when there is nothing to draw */
    bool Create( Ogre::SceneManager& sceneManager, const CTerrainDefinition& definition, const CORE::CString& resourceGroup, const Ogre::Vector3& origin, CORE::CString& problem );

    void Destroy( void );

    /** For settings that no definition has */
    COgreNextTerrain& GetTerrain( void );

    COgreNextTerrainShadow& GetShadow( void );

    /** The number of graphs that make layers */
    UInt32 GetGraphCount( void ) const;

    virtual const CORE::CString& GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( const Ogre::Camera& camera ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisible( bool isVisible ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetHeight( Float32 worldX, Float32 worldZ, Float32& height ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetBounds( Ogre::Vector3& lowest, Ogre::Vector3& highest ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString::StringVector& GetProblems( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< UInt8 >          TByteVector;
    typedef CORE::CString::StringVector     TNameVector;

    void AddProblem( const CORE::CString& problem );

    static bool ReadHeights( const CTerrainDefinition& definition, const CORE::CString& resourceGroup, const Ogre::Vector3& origin, CTerrainHeightField& field, CORE::CString& problem );

    /** The first component of a picture with 8 bits for each */
    static bool ReadBytes( const CORE::CString& name, const CORE::CString& resourceGroup, TByteVector& bytes, UInt32& width, UInt32& height, CORE::CString& problem );

    void MakeWeights( const CTerrainDefinition& definition, const CORE::CString& resourceGroup );

    void MakeHoles( const CTerrainDefinition& definition, const CORE::CString& resourceGroup );

    void MakeLayers( const CTerrainDefinition& definition, const CORE::CString& resourceGroup );

    /** An array with a slice for each layer: of the compressed pictures when they fit together, else of the others in one size. NULL when no layer has a picture */
    Ogre::TextureGpu* MakePictures( const CORE::CString& name, const TNameVector& pictures, const TNameVector& compressedPictures, const CORE::CString& resourceGroup, UInt32 size, const UInt8 fill[ 4 ], bool isColour );

    Ogre::TextureGpu* MakeCompressedPictures( const CORE::CString& name, const TNameVector& pictures, const CORE::CString& resourceGroup, bool isColour );

    bool IsHole( Float32 column, Float32 row ) const;

    COgreNextDefinedTerrain( const COgreNextDefinedTerrain& src );              /**< not implemented */
    COgreNextDefinedTerrain& operator=( const COgreNextDefinedTerrain& src );   /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
    COgreNextTerrain m_terrain;
    COgreNextTerrainGraphs m_graphs;
    COgreNextTerrainShadow m_shadow;
    CORE::CString m_name;
    CORE::CString m_resourceName;           /**< the start of the names of what is made */
    CORE::CString::StringVector m_problems;
    TByteVector m_holes;                    /**< of the whole terrain, row by row */
    UInt32 m_holeColumns;
    bool m_isHolePerQuad;
    Float32 m_holeThreshold;
    bool m_hasShadow;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H ? */
