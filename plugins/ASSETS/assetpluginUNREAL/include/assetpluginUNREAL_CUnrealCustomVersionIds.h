/*
 *  assetpluginUNREAL: Names of the custom versions the readers know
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGUID_H
#include "assetpluginUNREAL_CUnrealGuid.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGUID_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGUID_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The GUIDs of the custom versions the package readers branch on or report, with their names. Unknown GUIDs are kept by
 *  the version context and reported without a name.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealCustomVersionIds
{
    public:

    static CUnrealGuid EditorObjectVersion( void ) { return CUnrealGuid( 0xE4B068ED, 0xF49442E9, 0xA231DA0B, 0x2E46BB41 ); }
    static CUnrealGuid RenderingObjectVersion( void ) { return CUnrealGuid( 0x12F88B9F, 0x88754AFC, 0xA67CD90C, 0x383ABD29 ); }
    static CUnrealGuid ReleaseObjectVersion( void ) { return CUnrealGuid( 0x9C54D522, 0xA8264FBE, 0x94210746, 0x61B482D0 ); }
    static CUnrealGuid FrameworkObjectVersion( void ) { return CUnrealGuid( 0xCFFC743F, 0x43B04480, 0x939114DF, 0x171D2073 ); }
    static CUnrealGuid Ue5MainStreamObjectVersion( void ) { return CUnrealGuid( 0x697DD581, 0xE64F41AB, 0xAA4A51EC, 0xBEB7B628 ); }
    static CUnrealGuid Ue5ReleaseStreamObjectVersion( void ) { return CUnrealGuid( 0xD89B5E42, 0x24BD4D46, 0x8412ACA8, 0xDF641779 ); }
    static CUnrealGuid FortniteMainBranchObjectVersion( void ) { return CUnrealGuid( 0x601D1886, 0xAC644F84, 0xAA16D3DE, 0x0DEAC7D6 ); }
    static CUnrealGuid FortniteReleaseBranchObjectVersion( void ) { return CUnrealGuid( 0xE7086368, 0x6B234C58, 0x84391B70, 0x16265E91 ); }
    static CUnrealGuid SkeletalMeshCustomVersion( void ) { return CUnrealGuid( 0xD78A4A00, 0xE8584697, 0xBAA819B5, 0x487D46B4 ); }
    static CUnrealGuid AnimationObjectVersion( void ) { return CUnrealGuid( 0xAF43A65D, 0x7FD34947, 0x98733E8E, 0xD9C1BB05 ); }
    static CUnrealGuid AnimationPhysicsObjectVersion( void ) { return CUnrealGuid( 0x29E575DD, 0xE0A34627, 0x9D10D276, 0x232CDCEA ); }
    static CUnrealGuid CoreObjectVersion( void ) { return CUnrealGuid( 0x375EC13C, 0x06E448FB, 0xB50084F0, 0x262A717E ); }
    static CUnrealGuid BlueprintsObjectVersion( void ) { return CUnrealGuid( 0xB0D832E4, 0x1F894F0D, 0xACCF7EB7, 0x36FD4AA2 ); }
    static CUnrealGuid NiagaraObjectVersion( void ) { return CUnrealGuid( 0xF2AED0AC, 0x9AFE416F, 0x8664AA7F, 0xFA26D6FC ); }
    static CUnrealGuid InstancedStructCustomVersion( void ) { return CUnrealGuid( 0xE21E1CAA, 0xAF47425E, 0x89BF6AD4, 0x4C44A8BB ); }
    static CUnrealGuid RecomputeTangentCustomVersion( void ) { return CUnrealGuid( 0x5579F886, 0x933A4C1F, 0x83BA087B, 0x6361B92F ); }
    static CUnrealGuid SequencerObjectVersion( void ) { return CUnrealGuid( 0x7B5AE74C, 0xD2704C10, 0xA9585798, 0x0B212A5A ); }
    static CUnrealGuid Ue5SpecialProjectStreamObjectVersion( void ) { return CUnrealGuid( 0x59DA5D52, 0x12324948, 0xB8785978, 0x70B8E98B ); }
    static CUnrealGuid FoliageCustomVersion( void ) { return CUnrealGuid( 0x430C4D19, 0x71544970, 0x87699B69, 0xDF90B0E5 ); }
    static CUnrealGuid ControlRigObjectVersion( void ) { return CUnrealGuid( 0xA7820CFB, 0x20A74359, 0x8C542C14, 0x9623CF50 ); }

    /** The name of a known custom version, or NULL when the GUID is not one of the known ones */
    static const char* GetName( const CUnrealGuid& id );
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */
