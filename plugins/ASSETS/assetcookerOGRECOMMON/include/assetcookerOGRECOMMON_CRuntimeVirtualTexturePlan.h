/*
 *  assetcookerOGRECOMMON: The runtime virtual texture volumes that a cooked scene can hold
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#include "assetcookerOGRECOMMON_CIScenePropertySink.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREVOLUME_H
#include "assetcookerOGRECOMMON_CRuntimeVirtualTextureVolume.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREVOLUME_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREVOLUME_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The runtime virtual texture volumes of a scene of the intermediate that its cooked scene can hold: those of the scene, else those of the
 *  sidecar, found by the name of their node. The size in the world is the size of the volume times the length of the axes of the world matrix
 *  of its node.
 *
 *  A volume is left out, with the reason in the report, when its name is empty or holds white space, a comma or '=', when an earlier volume has its
 *  name, when its size is not above 0 along all axes and when its node is not in the scene file. A world height without a
 *  terrain node is left out of the kind with a warning, and a volume without a kind is left out.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CRuntimeVirtualTexturePlan
{
    public:

    typedef GUCEF::vector< CRuntimeVirtualTextureVolume > TVolumeVector;

    CRuntimeVirtualTexturePlan( const ASSETCONVERTER::CAssetScene& scene     ,
                                ASSETCONVERTER::CConversionReport& report    ,
                                const CORE::CString& sourceName              );

    /** The volumes of the sidecar when the scene has none */
    void SetSidecar( const CORE::CDataNode& sidecar );

    /** The names that the scene writer gives the nodes of the scene */
    void SetNodeNames( const CIScenePropertySink::TNameMap& nodeNames );

    void GetVolumes( TVolumeVector& volumes ) const;

    private:

    CRuntimeVirtualTexturePlan( const CRuntimeVirtualTexturePlan& src );              /**< not implemented */
    CRuntimeVirtualTexturePlan& operator=( const CRuntimeVirtualTexturePlan& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_sourceName;
    const CORE::CDataNode* m_sidecar;
    CIScenePropertySink::TNameMap m_nodeNames;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H ? */
