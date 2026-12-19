/*
 *  AssetConverterLib: the rig logic of the scene as a gucefANIMATION definition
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

#ifndef ASSETCONVERTERLIB_CRIGLOGICCONVERTER_H
#define ASSETCONVERTERLIB_CRIGLOGICCONVERTER_H

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#include "gucefANIMATION_CRigLogicDefinition.h"
#define GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

namespace GUCEF {
namespace ASSETCONVERTER {

/**
 *  Converts the rig logic of a scene (CAssetRigLogic) into the definition the runtime evaluates (ANIMATION::CRigLogicDefinition) and
 *  the file form of that definition ("<name>.guprig.<codec>": the data node document of CRigLogicDefinition::Serialize(), written
 *  by the data store codec that the last extension names, see CDataFileCodec).
 *
 *  The joints of the definition are named after the nodes of the skin that the rig refers to: joint j of the rig is the node
 *  skin.joints[ jointOfOutput[ j ] ]. A joint of the rig that is not in the skin (NoJoint) gets the empty name, which no bone of a
 *  skeleton has: the pose modifier leaves that joint alone. A rig that is refused by name, with the reason in the report:
 *  one that is not valid (CAssetRigLogic::IsValid()), one whose skin does not exist while joints name skin joints, a joint of the rig
 *  that names a skin joint beyond the skin, and a rig that states joint output representations other than vectors and Euler angles
 *  (the layer jbmd of a DNA): the definition reads the outputs of the joint matrix in that default only.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CRigLogicConverter
{
    public:

    /** The kind extension of the file form, without the dot: the file is "<name>.guprig.<codec>" */
    static const char* const FileExtension;

    /** Fills 'definition' from rig 'index' of the scene; false with the reason in 'report' (subject: the name of the rig) */
    static bool ToDefinition( const CAssetScene& scene, UInt32 index, ANIMATION::CRigLogicDefinition& definition, CConversionReport& report, const CORE::CString& source );

    /** The same for a rig that is not in a scene: 'skin' is the skin of the rig, NULL for a rig without joints in a skin */
    static bool ToDefinition( const CAssetRigLogic& rig, const CAssetScene* scene, ANIMATION::CRigLogicDefinition& definition, CConversionReport& report, const CORE::CString& source );

    /** The bytes of the file 'fileName' of 'definition', appended to 'bytes': the codec of the file is the one of its last extension; false (with the reason in the report) for a codec that is not registered */
    static bool ToFile( const ANIMATION::CRigLogicDefinition& definition, CORE::CDynamicBuffer& bytes, CConversionReport& report, const CORE::CString& source, const CORE::CString& fileName );
};

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

#endif /* ASSETCONVERTERLIB_CRIGLOGICCONVERTER_H ? */
