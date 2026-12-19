/*
 *  assetpluginBLEND: The importer of Blender files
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDIMPORTER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDIMPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIASSETIMPORTER_H
#include "AssetConverterLib_CIAssetImporter.h"
#define ASSETCONVERTERLIB_CIASSETIMPORTER_H
#endif /* ASSETCONVERTERLIB_CIASSETIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The importer "blend": reads .blend files (raw, gzip and zstd wrapped; every Blender version that writes its SDNA)
 *  through the VFS into the model (CBlendSceneBuilder). It keeps no state between calls, so the tasks of the
 *  pipeline can use it at the same time. The backup files that Blender writes (".blend1", ".blend2") are other files.
 *
 *  The settings of an asset are in the child "blend": 'exportHiddenObjects' exports the objects and collections that are
 *  hidden in renders (a collection that the view layer excludes stays out), 'evaluateModifiers' evaluates the modifier
 *  stacks of the meshes (off: the base meshes are exported), 'subdivisionLevelsCap' limits the levels of subdivision
 *  surface modifiers (0: the levels that the file asks for).
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendImporter : public ASSETCONVERTER::CIAssetImporter
{
    public:

    CBlendImporter( void );

    virtual ~CBlendImporter();

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetFileKinds( ASSETCONVERTER::TAssetFileKindVector& kinds ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The settings "blend": exportHiddenObjects (false), evaluateModifiers (true), subdivisionLevelsCap (0: the levels of the file) */
    virtual void GetDefaultSettings( CORE::CDataNode& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** NameHints, GenerateTangents (the reader does not write tangents), PruneEmptyNodes, MergeIdenticalMaterials */
    virtual void GetDefaultPostProcessors( CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Import( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDIMPORTER_H ? */
