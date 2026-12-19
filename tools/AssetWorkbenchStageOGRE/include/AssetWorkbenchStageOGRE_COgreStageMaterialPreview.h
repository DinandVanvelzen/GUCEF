/*
 *  AssetWorkbenchStageOGRE: the material preview of the Ogre 1.x stage backend: a material of a script on a sphere, a cube or a plane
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMATERIALPREVIEW_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMATERIALPREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H
#include "AssetWorkbenchLib_CIStageMaterialPreview.h"
#define ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The engine half of the material view on Ogre 1.x: the materials of an Ogre .material script, or of a Wavefront material
 *  library (.mtl, shown through the Ogre script CMaterialView::TranslateWavefrontLibrary() makes of it), read from a resource
 *  group; the material that is picked is put on a preview shape (a sphere, a cube or a plane, made by Ogre) that sits in the
 *  content node of the stage like a model does (GetModelView()). The inspector lists the first pass of the first technique: the
 *  lighting colours, the shininess, the culling and depth settings, and one row per texture slot with the size, format and
 *  memory of its texture. The colours, the shininess, the lighting switch, the depth write switch and the culling can be edited;
 *  the shaders of the scene are made again after an edit.
 *
 *  Made by COgreWorkbenchStage::CreateMaterialPreview() and owned by that stage.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageMaterialPreview : public ASSETWORKBENCH::CIStageMaterialPreview
{
    public:

    explicit COgreStageMaterialPreview( COgreWorkbenchStage& stage );

    virtual ~COgreStageMaterialPreview() GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  CIStageObject
     */

    /** Places the preview shape below the content node; the shape is placed by its own node, so the content node keeps its transform */
    virtual void SetTransform( const MATH::CTTransform3D< Float32 >& transform ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** The box of the shape; false while no shape is shown */
    virtual bool GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  CIStageMaterialPreview
     */

    virtual bool Show( const CORE::CString& group, const CORE::CString& materialName, ASSETWORKBENCH::EStagePrimitive primitive ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Reads the file as a script of a resource group of its own that holds the folder of the file, and shows its first
     *  material. The group is dropped again by Clear(). False for a path without a folder
     */
    virtual bool ShowFile( const CORE::CString& vfsPath, ASSETWORKBENCH::EStagePrimitive primitive ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ShowScript( const CORE::CString& group, const CORE::CString& scriptName, ASSETWORKBENCH::EStagePrimitive primitive, CORE::CString::StringVector& materialNames ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Clear( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void WriteInspectorData( CORE::CDataNode& root ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetInspectorDescriptors( GUI::CPropertyInspectorForm::TDescriptorMap& descriptors ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ApplyProperty( const CORE::CString& path, const CORE::CString& value ) GUCEF_VIRTUAL_OVERRIDE;

    /** "ogre-material" */
    virtual CORE::CString GetAdjustmentKind( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The preview shape as a model of the stage: the shell frames it and updates it like the model of an asset */
    virtual ASSETWORKBENCH::CModelView& GetModelView( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreStageMaterialPreview( const COgreStageMaterialPreview& src );
    COgreStageMaterialPreview& operator=( const COgreStageMaterialPreview& src );

    Ogre::MaterialPtr GetMaterial( void ) const;

    bool ShowShape( void );

    /** What was shown goes; the group that ShowFile() made stays */
    void Unshow( void );

    void DropFileGroup( void );

    private:

    COgreWorkbenchStage& m_stage;
    ASSETWORKBENCH::CModelView m_preview;
    CORE::CString::StringVector m_materialNames;
    CORE::CString m_selectedMaterial;
    CORE::CString m_groupName;
    CORE::CString m_fileGroup;
    ASSETWORKBENCH::EStagePrimitive m_primitive;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMATERIALPREVIEW_H ? */
