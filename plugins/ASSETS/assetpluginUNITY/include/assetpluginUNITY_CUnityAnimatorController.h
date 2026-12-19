/*
 *  assetpluginUNITY: the data of a Unity AnimatorController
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYANIMATORCONTROLLER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYANIMATORCONTROLLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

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
 *  The facts of an AnimatorController (class 91) or an AnimatorOverrideController (class 221, with its clips already
 *  substituted in the controller it overrides), with the state machines of every layer flattened: the states of
 *  sub state machines have ids "<sub>/<state>" and the transitions that start at or end at a sub state machine are
 *  resolved to states.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityAnimatorController
{
    public:

    /** Parameter types of m_AnimatorParameters */
    enum EParameterType
    {
        PARAMETERTYPE_FLOAT = 1,
        PARAMETERTYPE_INT = 3,
        PARAMETERTYPE_BOOL = 4,
        PARAMETERTYPE_TRIGGER = 9
    };

    /** Condition modes of m_Conditions */
    enum EConditionMode
    {
        CONDITION_IF = 1,
        CONDITION_IFNOT = 2,
        CONDITION_GREATER = 3,
        CONDITION_LESS = 4,
        CONDITION_EQUALS = 6,
        CONDITION_NOTEQUAL = 7
    };

    /** Blend types of a BlendTree */
    enum EBlendType
    {
        BLENDTYPE_SIMPLE1D = 0,
        BLENDTYPE_SIMPLEDIRECTIONAL2D = 1,
        BLENDTYPE_FREEFORMDIRECTIONAL2D = 2,
        BLENDTYPE_FREEFORMCARTESIAN2D = 3,
        BLENDTYPE_DIRECT = 4
    };

    struct GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP SParameter
    {
        CORE::CString name;
        Int32 type;                         /**< EParameterType */
        Float32 defaultValue;
        SParameter( void );
    };
    typedef GUCEF::vector< SParameter > TParameterVector;

    /** The AnimationClip a motion plays: where it is written and under which name */
    struct GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP SClip
    {
        CORE::CString guid;                 /**< as written in the reference: the key of an override */
        Int64 fileId;
        CORE::CString path;                 /**< VFS path of the .anim file or the model; empty when the GUID is not in the package */
        CORE::CString name;                 /**< the name of the animation: m_Name of the AnimationClip, the take name of a model */
        bool humanoid;                      /**< the clip holds muscle curves */
        SClip( void );
        bool IsValid( void ) const;
        bool IsSame( const SClip& other ) const;
    };

    struct GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP SBlendChild
    {
        SClip clip;
        Float32 threshold;
        Float32 position[ 2 ];
        Float32 timeScale;
        SBlendChild( void );
    };
    typedef GUCEF::vector< SBlendChild > TBlendChildVector;

    struct GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP SState
    {
        CORE::CString id;                   /**< the name, with the sub state machines in front: "<sub>/<state>" */
        Float32 speed;
        bool speedParameterActive;
        CORE::CString speedParameter;
        bool ikOnFeet;                      /**< m_IKOnFeet: the state puts the feet of a humanoid motion on the foot goals of its clips */
        bool hasTree;                       /**< the motion is a blend tree: 'blendType' and 'children', else 'clip' */
        SClip clip;
        Int32 blendType;
        CORE::CString blendParameter;
        CORE::CString blendParameterY;
        bool automaticThresholds;
        Float32 minThreshold;
        Float32 maxThreshold;
        TBlendChildVector children;
        SState( void );
    };
    typedef GUCEF::vector< SState > TStateVector;

    struct GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP SCondition
    {
        Int32 mode;                         /**< EConditionMode */
        CORE::CString parameter;
        Float32 threshold;
        SCondition( void );
    };
    typedef GUCEF::vector< SCondition > TConditionVector;

    struct GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP STransition
    {
        Int32 from;                         /**< index into the states, -1 for Any State */
        Int32 to;
        bool hasExitTime;
        Float32 exitTime;
        Float32 duration;
        bool fixedDuration;                 /**< 'duration' is in seconds, else a fraction of the length of the source */
        Float32 offset;
        Int32 interruptionSource;           /**< 0 none, 1 source, 2 destination, 3 and 4 both */
        bool canTransitionToSelf;
        TConditionVector conditions;
        STransition( void );
    };
    typedef GUCEF::vector< STransition > TTransitionVector;

    struct GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP SLayer
    {
        CORE::CString name;
        Float32 weight;
        Int32 blendingMode;                 /**< 0 override, 1 additive */
        Int32 entryState;                   /**< -1 when the layer has no state */
        TStateVector states;
        TTransitionVector transitions;
        CORE::CString::StringVector maskBones;  /**< bones of the AvatarMask of the layer (transform paths, weight above 0); empty: no mask */
        SLayer( void );
    };
    typedef GUCEF::vector< SLayer > TLayerVector;

    CORE::CString name;
    TParameterVector parameters;
    TLayerVector layers;

    CUnityAnimatorController( void );

    /** Index of the parameter of that name, -1 when there is none */
    Int32 FindParameter( const CORE::CString& parameterName ) const;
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYANIMATORCONTROLLER_H ? */
