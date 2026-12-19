/*
 *  assetpluginABC: CAbcSceneBuilder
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCSCENEBUILDER_H
#define GUCEF_ASSETPLUGIN_ABC_CABCSCENEBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#include "assetpluginABC_CAbcArchive.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCMESHREADER_H
#include "assetpluginABC_CAbcMeshReader.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#include "assetpluginABC_CAbcTimeSampling.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_MACROS_H
#include "assetpluginABC_macros.h"
#define GUCEF_ASSETPLUGIN_ABC_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ABC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Builds the model from an opened archive: one node per object (the top object of the archive is no node), the transforms
 *  of the Xform objects, polygon meshes with the materials the face sets name, cameras, the animation of the transforms and
 *  of the vertices, and points and curves as extras of their node.
 *
 *  The coordinate system is that of Alembic: right is +X, up is +Y and the camera looks along -Z. The archive says nothing about
 *  the unit of its lengths: one unit is taken as one metre, which the report states.
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcSceneBuilder
{
    public:

    CAbcSceneBuilder( const CAbcArchive& archive                   ,
                      const CORE::CString& vfsPath                 ,
                      ASSETCONVERTER::CAssetScene& scene           ,
                      ASSETCONVERTER::CConversionReport& report    );

    ~CAbcSceneBuilder();

    /** Fills the scene; false when there is nothing to convert */
    bool Build( void );

    private:

    CAbcSceneBuilder( const CAbcSceneBuilder& src );
    CAbcSceneBuilder& operator=( const CAbcSceneBuilder& src );

    void ReadFacts( void );

    void ReadObject( UInt32 object, Int32 parentNode );

    void ReadVisibility( UInt32 object, UInt32 node );

    void ReadXform( UInt32 object, UInt32 node );

    void ReadMesh( UInt32 object, UInt32 node, bool isSubD );

    void ReadMorphSamples( const CAbcMeshReader& reader, ASSETCONVERTER::CAssetMesh& mesh, const GUCEF::vector< GUCEF::vector< UInt32 > >& submeshPoints, const GUCEF::vector< Float32 >& basePositions, const GUCEF::vector< UInt32 >& faceCounts, const GUCEF::vector< UInt32 >& cornerPoints, UInt32 node, const CORE::CString& name );

    void ReadCamera( UInt32 object, UInt32 node );

    void ReadPoints( UInt32 object, UInt32 node );

    void ReadCurves( UInt32 object, UInt32 node );

    void FinishAnimation( void );

    Int32 FindOrAddMaterial( const CORE::CString& name );

    void NoteTimes( const CAbcTimeSampling& sampling, UInt64 sampleCount );

    CORE::CDataNode* GetNodeFacts( UInt32 node );

    const CAbcArchive& m_archive;
    CORE::CString m_vfsPath;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    ASSETCONVERTER::CAssetAnimation m_animation;
    Float32 m_firstTime;
    Float32 m_lastTime;
    Float32 m_frameRate;
    bool m_hasTimes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCSCENEBUILDER_H ? */
