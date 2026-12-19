/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#define GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A rig program: the data of a procedural rig (the editor graph of a control rig) as a list of unit nodes with their
 *  inputs, run in a fixed order per event. This class is the document; running it is the task of the rig program
 *  instance.
 *
 *  - units: the length unit of the translations in the program literals ("m", "cm"), and axes: the coordinate
 *    convention of the literals ("engine" for the convention of the skeleton, or the name of a source convention such
 *    as "unreal"); empty means the units and axes of the skeleton the program is bound to;
 *  - variables: named values of the program with a type name and a default as text; the graph that runs the program
 *    can set them;
 *  - nodes: unit nodes. A node has an id (unique), the name of its unit, per input pin either a literal (text, the form the
 *    unit reads) or a link to the output pin of another node, and the names of its output pins;
 *  - events: per event name ("forward", "backward", "construction") the ids of the nodes in the order they run. Control
 *    flow nodes (sequence, branch) are nodes like the others.
 *
 *  Stand-alone DataNode form ".rigprogram.json" (see CAnimationJsonCodec::RigProgramFileExtension): format
 *  "rigprogram", version, units, axes, variables (an array of name, type, default), nodes (an array of id, unit,
 *  inputs: an object of pin name to a literal text or to an object { node, pin }, outputs: an array of pin names) and
 *  events (an object of event name to an array of node ids).
 *
 *  Not thread safe for modification; a const program may be read from any thread.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigProgramDefinition : public CORE::CIDataNodeSerializable
{
    public:

    struct GUCEF_ANIMATION_PUBLIC_CPP SVariable
    {
        CORE::CString name;                         /**< unique within the program */
        CORE::CString type;                         /**< for example "float", "bool", "vector", "transform" */
        CORE::CString defaultValue;                 /**< as text, empty for the default of the type */
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP SInput
    {
        CORE::CString pin;                          /**< unique within the node */
        CORE::CString literal;                      /**< the value as text when the input is not a link */
        CORE::CString node;                         /**< the id of the node that has the output pin, empty for a literal */
        CORE::CString outputPin;                    /**< the output pin of that node */

        bool IsLink( void ) const;
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP SNode
    {
        CORE::CString id;                           /**< unique within the program */
        CORE::CString unit;                         /**< the name of the unit, such as "GetTransform" */
        GUCEF::vector< SInput > inputs;
        CORE::CString::StringVector outputs;

        const SInput* FindInput( const CORE::CString& pin ) const;
    };

    /**
     *  An item of the hierarchy of the program: the bones of the rig (they are the skeleton the program was made for; the
     *  skeleton the program is bound to provides them at run time) and the items the program adds to the skeleton: nulls,
     *  controls, curves. Transforms are literals in the units and axes of the program; items come parents first.
     */
    class GUCEF_ANIMATION_PUBLIC_CPP SHierarchyItem
    {
        public:

        CORE::CString name;                         /**< unique within the items of its type */
        CORE::CString type;                         /**< "Bone", "Null", "Control", "Curve", "Reference", "RigidBody", "Connector", "Socket" */
        CORE::CString parentType;                   /**< the type of the parent, empty for none */
        CORE::CString parent;                       /**< the name of the parent, empty for none */
        CORE::CString::StringVector otherParents;   /**< "Type:Name:Weight" of further parents that do not drive the item (space switching) */
        CORE::CString initial;                      /**< the initial transform (local to the parent, of a control local to its offset); empty for identity */
        bool isInitialGlobal;                       /**< 'initial' is in model space */
        CORE::CString offset;                       /**< control: the offset transform, local to the parent; empty for identity */
        CORE::CString controlType;                  /**< control: "Bool", "Float", "Integer", "Vector2D", "Position", "Scale", "Rotator", "Transform", "TransformNoScale", "EulerTransform", "ScaleFloat" */
        CORE::CString animationType;                /**< control: "AnimationControl", "AnimationChannel", "ProxyControl", "VisualCue" */
        CORE::CString primaryAxis;                  /**< control: "X", "Y" or "Z", the axis of the translation that holds the value of a scalar control */
        bool isShapeVisible;                        /**< control: whether its shape is shown */

        SHierarchyItem( void );
    };

    typedef GUCEF::vector< SVariable > TVariableVector;
    typedef GUCEF::vector< SHierarchyItem > THierarchyItemVector;
    typedef GUCEF::vector< SNode > TNodeVector;
    typedef GUCEF::map< CORE::CString, CORE::CString::StringVector > TEventMap;

    /** The value of the format member of the stand-alone DataNode form */
    static const char* const FormatName;            /**< "rigprogram" */
    static const UInt32 FormatVersion = 2;         /**< 2 adds the hierarchy; 1 is read */

    static const char* const EventForward;          /**< "forward": every update, after the pose was evaluated */
    static const char* const EventBackward;         /**< "backward" */
    static const char* const EventConstruction;     /**< "construction": once, when the program is bound */

    CORE::CString units;
    CORE::CString axes;
    TVariableVector variables;
    THierarchyItemVector hierarchy;                 /**< empty: the items are the bones of the skeleton the program is bound to */
    TNodeVector nodes;
    TEventMap events;

    CRigProgramDefinition( void );
    CRigProgramDefinition( const CRigProgramDefinition& src );
    virtual ~CRigProgramDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CRigProgramDefinition& operator=( const CRigProgramDefinition& src );

    /** NULL when there is none of that id or name. Linear, not for the hot path */
    const SNode* FindNode( const CORE::CString& id ) const;
    const SVariable* FindVariable( const CORE::CString& name ) const;

    /** The hierarchy item of a type and name, NULL for none. Linear, not for the hot path */
    const SHierarchyItem* FindHierarchyItem( const CORE::CString& type, const CORE::CString& name ) const;

    /** The node ids of an event in running order; NULL when the program has no such event */
    const CORE::CString::StringVector* FindEvent( const CORE::CString& eventName ) const;

    /**
     *  Variable names are non-empty and unique and have a type; node ids are non-empty and unique and have a unit;
     *  pins of a node are non-empty and unique; every link names a node and an output pin of that node (when the node
     *  lists its outputs); every event lists nodes that exist, each at most once. The first problem is given in 'problem'.
     */
    bool Validate( CORE::CString& problem ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/** A shared, immutable rig program */
typedef CORE::CTSharedPtr< const CRigProgramDefinition, MT::CMutex > TRigProgramDefinitionPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H ? */
