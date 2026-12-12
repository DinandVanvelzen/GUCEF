/*
 *  assetpluginUNITY: the reader of Unity AnimatorControllers (.controller) and AnimatorOverrideControllers (.overridecontroller)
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYANIMATORCONTROLLERREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYANIMATORCONTROLLERREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#include "AssetConverterLib_CAssetAnimationGraph.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYANIMATORCONTROLLER_H
#include "assetpluginUNITY_CUnityAnimatorController.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYANIMATORCONTROLLER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYANIMATORCONTROLLER_H ? */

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
 *  Reads an AnimatorController (class 91) or an AnimatorOverrideController (class 221) into a CUnityAnimatorController
 *  and builds the animation graph of it:
 *
 *  - the parameters (Float, Int, Bool, Trigger) become graph parameters;
 *  - one layer: its state machine is the root; more layers: a layer node over the machines (blend mode, default weight,
 *    the bones of the AvatarMask);
 *  - a state with a clip becomes a clip node, a state with a Simple1D blend tree a blendSpace1D (the time scale of a
 *    child is the speed of its sample), the 2D blend trees a blendSpace2D (directional; the cartesian one is
 *    triangulated and reported as approximated); a Direct or nested blend tree is reported and its first clip is used;
 *  - transitions: the conditions are one group of the "when" of the transition, the exit time, the duration (in seconds,
 *    or "durationFraction" when it is relative), the offset and the interruption source are kept; Any State transitions
 *    start at "any";
 *  - an override controller reads the controller it overrides and replaces its clips;
 *  - not converted and reported: state machine behaviours, synced layers, the IK pass, mirror and cycle offset
 *    parameters, solo transitions, the exit transitions of sub state machines, entry transitions with conditions.
 *
 *  The clips are named by tokens: the VFS path of the .anim file (or the model) and the name of the animation.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityAnimatorControllerReader
{
    public:

    explicit CUnityAnimatorControllerReader( CUnityProject& project );

    /** Reads the .controller or .overridecontroller file */
    bool ReadAsset( const CORE::CString& vfsPath, CUnityAnimatorController& out );

    /** The graph of a controller; false when it has no state with a motion */
    bool BuildGraph( const CUnityAnimatorController& controller, ASSETCONVERTER::CAssetAnimationGraph& graph );

    private:

    struct SMachine
    {
        Int64 defaultState;
        GUCEF::vector< Int64 > ownFileIds;      /**< the file IDs of the states of this machine */
        GUCEF::vector< Int32 > ownStates;       /**< their indices in the layer */
        GUCEF::vector< Int32 > allStates;       /**< the states of this machine and of the machines below it */
        SMachine( void );
    };
    typedef GUCEF::map< Int64, SMachine > TMachineMap;
    typedef GUCEF::map< Int64, Int32 > TStateMap;

    struct SLayerContext
    {
        const CUnityYamlFile* file;
        CUnityAnimatorController::SLayer* layer;
        TMachineMap machines;
        TStateMap states;
        Int64 topMachine;
        CORE::CString subject;
        SLayerContext( void );
    };

    bool ReadController( const CORE::CString& vfsPath, CUnityAnimatorController& out );
    bool ReadOverride( const CORE::CString& vfsPath, const CORE::CDataNode& body, CUnityAnimatorController& out );
    void ReadLayer( const CUnityYamlFile& file, const CORE::CDataNode& layerNode, UInt32 index, const CORE::CString& subject, CUnityAnimatorController& out );
    void ReadMask( const CORE::CDataNode& layerNode, const CORE::CString& subject, CUnityAnimatorController::SLayer& layer );
    void CollectMachine( SLayerContext& context, Int64 machineId, const CORE::CString& prefix, GUCEF::vector< Int32 >& all );
    void ReadState( SLayerContext& context, const CORE::CDataNode& body, const CORE::CString& prefix, CUnityAnimatorController::SState& state );
    void ReadMotion( SLayerContext& context, const CORE::CDataNode* reference, CUnityAnimatorController::SState& state );
    void ReadBlendTree( SLayerContext& context, const CORE::CDataNode& tree, CUnityAnimatorController::SState& state );
    bool FindFirstClip( SLayerContext& context, const CORE::CDataNode* reference, CUnityAnimatorController::SClip& clip, UInt32 depth );
    bool ResolveClip( const CORE::CDataNode* reference, CUnityAnimatorController::SClip& clip );
    void ReadTransitions( SLayerContext& context, Int64 machineId );
    void AddTransition( SLayerContext& context, const CORE::CDataNode& body, const GUCEF::vector< Int32 >& froms );
    void AddTransitionsOfReferences( SLayerContext& context, const CORE::CDataNode* list, const GUCEF::vector< Int32 >& froms );

    CUnityAnimatorControllerReader( const CUnityAnimatorControllerReader& src );              /**< not implemented */
    CUnityAnimatorControllerReader& operator=( const CUnityAnimatorControllerReader& src );   /**< not implemented */

    CUnityProject& m_project;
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYANIMATORCONTROLLERREADER_H ? */
