/*
 *  AssetWorkbenchLib: the material view: the materials of a script on a sphere, a cube or a plane, with their values in the inspector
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

#ifndef ASSETWORKBENCHLIB_CMATERIALVIEW_H
#define ASSETWORKBENCHLIB_CMATERIALVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The materials of an Ogre .material script, or of a Wavefront material library (.mtl), which is shown through the Ogre
 *  script TranslateWavefrontLibrary() makes of it. The script is read from a resource group, the material that is picked is put on a
 *  preview shape (a sphere, a cube or a plane, made by Ogre) that sits in the stage like a model does (GetPreview()), and the
 *  inspector lists the first pass of the first technique: the lighting colours, the shininess, the culling and depth settings,
 *  and one row per texture slot with the size, format and memory of its texture. The colours, the shininess, the lighting switch
 *  and the depth write switch can be edited; the shaders of the scene are made again after an edit.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CMaterialView
{
    public:

    enum EShape
    {
        SHAPE_SPHERE = 0    ,
        SHAPE_CUBE          ,
        SHAPE_PLANE         ,
        SHAPE_COUNT
    };

    explicit CMaterialView( CWorkbenchStage& stage );

    ~CMaterialView();

    /** Reads the script (or .mtl library) of a resource group and shows its first material */
    bool LoadScript( const CORE::CString& groupName, const CORE::CString& scriptName );

    /** Shows a material that Ogre knows already (also one of a model) */
    bool ShowMaterial( const CORE::CString& materialName, const CORE::CString& groupName );

    void Unload( void );

    const CORE::CString::StringVector& GetMaterialNames( void ) const;
    const CORE::CString& GetSelectedMaterial( void ) const;

    void SetShape( EShape shape );
    EShape GetShape( void ) const;
    static const char* GetShapeName( EShape shape );

    /** The preview shape, in the stage: the shell frames it and updates it like a model */
    CModelView& GetPreview( void );

    /** The names of the materials a script defines ("material <name>" at the start of a line, with the quotes of a name taken off) */
    static void ParseMaterialNames( const CORE::CString& scriptText, CORE::CString::StringVector& names );

    /**
     *  An Ogre material script for the materials of a Wavefront material library: per "newmtl" a material named
     *  namePrefix + "/" + its name with the colours (Ka, Kd, Ks and Ns), the opacity (d, Tr) and the texture of map_Kd below
     *  'textureFolder'. A picture that 'textures' does not list (when it is given) is left out. False for a text without materials
     */
    static bool TranslateWavefrontLibrary( const CORE::CString& libraryText, const CORE::CString& namePrefix, const CORE::CString& textureFolder,
                                           const CORE::CString::StringSet* textures, CORE::CString& script );

    /** The picture files map_Kd names, as TranslateWavefrontLibrary() places them below 'textureFolder' */
    static void ListWavefrontTextures( const CORE::CString& libraryText, const CORE::CString& textureFolder, CORE::CString::StringVector& files );

    void WriteInspectorData( CORE::CDataNode& root ) const;
    void GetInspectorDescriptors( GUI::CPropertyInspectorForm::TDescriptorMap& descriptors ) const;
    bool ApplyProperty( const CORE::CString& path, const CORE::CString& value );

    private:

    CMaterialView( const CMaterialView& src );
    CMaterialView& operator=( const CMaterialView& src );

    Ogre::MaterialPtr GetMaterial( void ) const;
    bool ShowShape( void );

    private:

    CWorkbenchStage& m_stage;
    CModelView m_preview;
    CORE::CString::StringVector m_materialNames;
    CORE::CString m_selectedMaterial;
    CORE::CString m_groupName;
    EShape m_shape;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CMATERIALVIEW_H ? */
