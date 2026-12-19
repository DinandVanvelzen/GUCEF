/*
 *  assetpluginMAX: the scene of a 3ds Max file read into the intermediate model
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXSCENEREADER_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXSCENEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXFILE_H
#include "assetpluginMAX_CMaxFile.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXFILE_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H
#include "assetpluginMAX_CMaxScene.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXASSETMETADATA_H
#include "assetpluginMAX_CMaxAssetMetaData.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXASSETMETADATA_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXASSETMETADATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXCONTROLLERREADER_H
#include "assetpluginMAX_CMaxControllerReader.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXCONTROLLERREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXCONTROLLERREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXMATERIALREADER_H
#include "assetpluginMAX_CMaxMaterialReader.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXMATERIALREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a 3ds Max file into the intermediate model.
 *
 *  Converted: the node hierarchy (name, parent, transform from the Position/Rotation/Scale controller), the geometry of
 *  Editable Poly objects (triangles, smoothing group normals, texture coordinate sets, material ids) with the object offset of
 *  the node applied to the vertices, and the Multi/Sub-Object and Standard (Legacy) materials with their bitmaps
 *  (CMaxMaterialReader).
 *
 *  Reported, not converted: the objects that are not an Editable Poly (Editable Mesh, primitives, shapes, lights, cameras,
 *  helpers), the modifiers of a node (Skin, TurboSmooth, Unwrap UVW, ...: the base object is converted), animation keys, other
 *  material classes and map slots, and every other stream of the file (Config, VideoPostQueue, SaveConfigData, ClassData,
 *  DllDirectory, ScriptedCustAttribDefs and the summaries: render, viewport and plug-in settings that are not part of the model).
 *
 *  The scene is left in the coordinate system of the file: right is +X, up is +Z and forward is +Y. The system unit is not
 *  read from the file: a unit is taken as one inch, the default of 3ds Max.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxSceneReader
{
    public:

    CMaxSceneReader( const CORE::CString& vfsPath                   ,
                     ASSETCONVERTER::CAssetPackContext& context     ,
                     ASSETCONVERTER::CAssetScene& scene             ,
                     ASSETCONVERTER::CConversionReport& report      );

    ~CMaxSceneReader();

    bool Read( void );

    private:

    CMaxSceneReader( const CMaxSceneReader& src );              /**< not implemented */
    CMaxSceneReader& operator=( const CMaxSceneReader& src );   /**< not implemented */

    typedef GUCEF::vector< UInt32 > TObjectVector;
    typedef GUCEF::map< UInt32, TObjectVector > TChildMap;
    typedef GUCEF::map< CORE::CString, Int32 > TMeshMap;

    void ReadFacts( void );

    void ReadNodes( void );

    void ReadNode( UInt32 object, Int32 parent, const TChildMap& children, CMaxControllerReader& controllers, CMaxMaterialReader& materials, GUCEF::vector< bool >& visited );

    void ReadGeometry( UInt32 object, Int32 assetNode, const CORE::CString& nodeName, CMaxControllerReader& controllers, CMaxMaterialReader& materials );

    /** The Editable Poly or Editable Mesh below the object of a node: the object itself, or the base object of a derived object with modifiers; -1 when there is none. 'isMesh' tells which */
    Int32 FindEditableGeometry( Int32 object, UInt32 depth, bool& isMesh, CORE::CString::StringVector& skipped ) const;

    bool IsNode( Int32 object ) const;

    private:

    CORE::CString m_vfsPath;
    ASSETCONVERTER::CAssetPackContext& m_context;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    CMaxFile m_file;
    CMaxScene m_model;
    CMaxAssetMetaData m_assets;
    TMeshMap m_meshes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXSCENEREADER_H ? */
