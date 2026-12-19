/*
 *  AssetWorkbenchStageOGRENEXT: the material preview of the cook target "ogrenext"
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMATERIALPREVIEW_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMATERIALPREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H
#include "AssetWorkbenchLib_CIStageMaterialPreview.h"
#define ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

namespace Ogre
{
    class HlmsPbsDatablock;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextWorkbenchStage;

/**
 *  The engine half of the material view on OgreNext: the datablocks of a ".material.json" script of a resource group (read into the
 *  HlmsManager by COgreNextStageResourceLocations), of which one is put on a preview shape (a sphere, a cube or a plane that
 *  OgreNext makes as prefab meshes) that sits in the content node of the stage like a model does (GetModelView()).
 *
 *  The inspector lists the datablock: the kind of HLMS, and for a physically based datablock the workflow, the diffuse, specular and
 *  emissive colours, the roughness, metalness, fresnel, transparency, normal map weight and two sided lighting, and one row per
 *  texture slot that holds a texture, with the size, format and memory of the texture. The colours, roughness, metalness, transparency,
 *  normal map weight and two sided lighting can be edited. A datablock is shared by every renderable that uses it, so an edit
 *  shows on all of them. The adjustment that a material edit writes is "ogrenext-hlms".
 *
 *  Made by COgreNextWorkbenchStage::CreateMaterialPreview() and owned by that stage.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageMaterialPreview : public ASSETWORKBENCH::CIStageMaterialPreview
{
    public:

    /** The kind of adjustment that a material edit of this line writes */
    static const CORE::CString AdjustmentKind;

    explicit COgreNextStageMaterialPreview( COgreNextWorkbenchStage& stage );

    virtual ~COgreNextStageMaterialPreview() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The names of the datablocks that the text of a ".material.json" script defines, in the order of the script: the keys of the
     *  objects of its HLMS sections ("pbs", "unlit"), not those of the "samplers", "macroblocks" and "blendblocks" sections. False
     *  for text that is not an object
     */
    static bool ReadDatablockNames( const CORE::CString& json, CORE::CString::StringVector& names );

    /*
     *  CIStageObject
     */

    virtual void SetTransform( const MATH::CTTransform3D< Float32 >& transform ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** The box of the shape; false while no shape is shown */
    virtual bool GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  CIStageMaterialPreview
     */

    /** Shows a datablock of any HLMS by its name; the group is where the script was found */
    virtual bool Show( const CORE::CString& group, const CORE::CString& materialName, ASSETWORKBENCH::EStagePrimitive primitive ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Reads the file as a script of a resource group of its own that holds the folder of the file, and shows its first
     *  datablock. The group is dropped again by Clear(). False for a path without a folder
     */
    virtual bool ShowFile( const CORE::CString& vfsPath, ASSETWORKBENCH::EStagePrimitive primitive ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads the ".material.json" scripts next to the script into the HLMS and shows the first datablock of the script; a Wavefront library has no translation on this line */
    virtual bool ShowScript( const CORE::CString& group, const CORE::CString& scriptName, ASSETWORKBENCH::EStagePrimitive primitive, CORE::CString::StringVector& materialNames ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Clear( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void WriteInspectorData( CORE::CDataNode& root ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetInspectorDescriptors( GUI::CPropertyInspectorForm::TDescriptorMap& descriptors ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ApplyProperty( const CORE::CString& path, const CORE::CString& value ) GUCEF_VIRTUAL_OVERRIDE;

    /** "ogrenext-hlms" */
    virtual CORE::CString GetAdjustmentKind( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The preview shape as a model of the stage: the shell frames it and updates it like the model of an asset */
    virtual ASSETWORKBENCH::CModelView& GetModelView( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The physically based datablock that is shown; NULL when none is shown or the datablock is of another HLMS */
    Ogre::HlmsPbsDatablock* GetPbsDatablock( void ) const;

    private:

    COgreNextStageMaterialPreview( const COgreNextStageMaterialPreview& src );
    COgreNextStageMaterialPreview& operator=( const COgreNextStageMaterialPreview& src );

    /** Makes the shape mesh of the shown primitive and shows it with the selected datablock */
    bool ShowShape( void );

    /** What was shown goes, and the shape mesh with it; the group that ShowFile() made stays */
    void Unshow( void );

    void DropFileGroup( void );

    private:

    COgreNextWorkbenchStage& m_stage;
    ASSETWORKBENCH::CModelView* m_preview;  /**< the shape as a model of the stage; made with the preview, so the header needs no more than its name */
    CORE::CString::StringVector m_materialNames;
    CORE::CString m_selectedMaterial;
    CORE::CString m_groupName;
    CORE::CString m_fileGroup;
    CORE::CString m_shapeMeshName;      /**< the mesh of the shape that is shown, empty when none is */
    CORE::CString m_shapeSourceGroup;   /**< the resource group that holds the 1.x mesh the shape was imported from, empty when none */
    ASSETWORKBENCH::EStagePrimitive m_primitive;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMATERIALPREVIEW_H ? */
