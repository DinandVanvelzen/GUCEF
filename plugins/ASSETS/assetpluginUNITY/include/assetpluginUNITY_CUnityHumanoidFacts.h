/*
 *  assetpluginUNITY: the facts of Unity humanoid rigs and clips in the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYHUMANOIDFACTS_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYHUMANOIDFACTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes what Unity's humanoid rigs and muscle-space clips carry into the rig facts of the scene (CAssetScene::rig,
 *  which the sidecar keeps), for the clip import of gucefANIMATION:
 *
 *  - "roles": per bone of the avatar its human bone as a role id of the humanoid profile ("Left Thumb Proximal" becomes
 *    "LeftThumbProximal"); these are the role hints of the skeleton;
 *  - "humanoid" / "avatar": the human description of the model's .meta file (ModelImporter humanDescription), in
 *    Unity's space ("space": "unity"): "bones", an array of { "bone", "human", "role" } with "limit" { "min", "max",
 *    "center" (three numbers each, degrees, per degree of freedom x, y, z), "length" } for bones whose limits are not
 *    the defaults; "skeleton", the pose of the avatar, an array of { "name", "parent", "position", "rotation", "scale" };
 *    and the numbers "armTwist", "foreArmTwist", "upperLegTwist", "legTwist", "armStretch", "legStretch",
 *    "feetSpacing", "hasTranslationDoF" and "rootMotionBone" where the file has them;
 *  - "humanoid" / "clips": per AnimationClip with muscle curves an object with "name", "sampleRate", "loop", "start",
 *    "stop", "animation" (the name of the animation of the scene that holds its transform curves, when it has any) and
 *    "curves", an array of { "name", "times", "values", "inSlopes", "outSlopes" } with the Hermite keys of the curve
 *    (slopes per second), "stepped" (the indices of keys whose value holds until the next key, for an infinite out slope
 *    or an infinite in slope of the next key; infinite slopes are written as 0) and "weighted" (true when the curve has weighted tangents, which the slopes approximate).
 *
 *  The curves keep the names of the clip ("Spine Front-Back", "LeftHand.Index.1 Stretched", "RootT.x", "LeftFootQ.w").
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityHumanoidFacts
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    static const char* const MemberName;        /**< "humanoid" */

    /** A human bone name of Unity as a role id of the humanoid profile: the spaces taken out */
    static CORE::CString ToRoleId( const CORE::CString& humanName );

    /**
     *  Reads the humanDescription of a ModelImporter mapping into the rig facts of the scene. The number of bones it
     *  maps; 0 when the importer has no human description. 'project' may be NULL; else what is read is reported.
     */
    static UInt32 ReadHumanDescription( const CORE::CDataNode& importer       ,
                                        ASSETCONVERTER::CAssetScene& scene    ,
                                        CUnityProject* project                ,
                                        const CORE::CString& subject          );

    /** Adds an entry for a clip with muscle curves to "humanoid" / "clips" of the rig facts */
    static CORE::CDataNode* AddClip( ASSETCONVERTER::CAssetScene& scene, const CORE::CString& name );

    /**
     *  Adds a curve to the "curves" of a clip entry. Non-finite slopes are written as 0 and a key is listed as
     *  stepped when its out slope or the in slope of the next key is not finite. All vectors have one element per key.
     */
    static bool AddCurve( CORE::CDataNode& clip                 ,
                          const CORE::CString& name             ,
                          const TFloatVector& times             ,
                          const TFloatVector& values            ,
                          const TFloatVector& inSlopes          ,
                          const TFloatVector& outSlopes         ,
                          bool weighted                         );

    /** The clip entries of the rig facts, NULL when there are none */
    static const CORE::CDataNode* FindClips( const ASSETCONVERTER::CAssetScene& scene );

    /** The avatar of the rig facts, NULL when there is none */
    static const CORE::CDataNode* FindAvatar( const ASSETCONVERTER::CAssetScene& scene );

    private:

    CUnityHumanoidFacts( void );    /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYHUMANOIDFACTS_H ? */
