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

#ifndef GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H
#define GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#include "gucefANIMATION_CRigProgramDefinition.h"
#define GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGVALUE_H
#include "gucefANIMATION_CRigValue.h"
#define GUCEF_ANIMATION_CRIGVALUE_H
#endif /* GUCEF_ANIMATION_CRIGVALUE_H ? */

#ifndef GUCEF_ANIMATION_CRIGHIERARCHY_H
#include "gucefANIMATION_CRigHierarchy.h"
#define GUCEF_ANIMATION_CRIGHIERARCHY_H
#endif /* GUCEF_ANIMATION_CRIGHIERARCHY_H ? */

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

class CIAnimationGroundProbe;

/**
 *  A rig program running on a skeleton: the state of one use of a CRigProgramDefinition. It holds
 *  - the hierarchy: the bones of the skeleton as the items of the program, followed by the items of the hierarchy of the
 *    program that are not bones (nulls, controls, curves; CRigProgramDefinition::hierarchy), twice. The initial hierarchy starts as the
 *    bind pose of the skeleton and is what units read and write with their "initial" option; the current hierarchy is
 *    loaded from the pose the program works on at every run;
 *  - the values of the variables of the program and of every output pin of every unit;
 *  - the units, bound once, in the order that the events of the program name (a unit that a unit of the event takes input
 *    from, and that no event names, runs before it).
 *
 *  Pins, values and links: a unit asks for its inputs by pin name (ResolveInput()) and for its outputs (ResolveOutput())
 *  and gets pointers to values that live as long as the instance. A pin is
 *  - the literal text of the node (parsed by the type the unit asks for), or the default of the unit when the node has
 *    none;
 *  - a link to the output pin of another node; a link may name a part of a structured output ("Transform.Translation",
 *    "Result.X"), which is copied into a value of its own before the unit runs;
 *  - made of sub pins: a pin "Value" that the node does not have, with literals or links on "Value.X", "Value.Y", is
 *    assembled from them before the unit runs (components of vectors, quaternions and transforms; the item of an item
 *    pin comes from "Item.Name").
 *  The pin "$loop" is not a pin of a unit either: a node that has it (a link to an output of an iterator unit, see
 *  CRigUnitsLoop) is part of the body of that loop and runs once per iteration, at the place in the schedule of the last
 *  node of the body. The nodes that no event lists and that take an element, an index or a ratio from the iterator, or
 *  an output of a node of the body, are part of the body too. The iterator runs once before the body, in the order of
 *  the schedule, and gives the count.
 *  The pin "$run" is not a pin of a unit: a node that has it runs only when the boolean it holds (a literal or a link
 *  to the output "True" or "False" of a branch unit) is true; this is how the branches of control flow are written.
 *
 *  Units and axes: the literals of a program are in the unit of length and the axes of the program (CRigProgramDefinition
 *  units and axes, for example "cm" and "unreal"); the values inside the program, and the hierarchy, are in those of the
 *  skeleton (metres, the default axes of gucefMATH). The literals are converted once when they are parsed, by the kind of
 *  the pin (LITERALKIND_LENGTH for lengths and positions, LITERALKIND_DIRECTION for directions, quaternions and
 *  transforms always as rotations). Units that depend on the axes of the source (euler angles, rotators) convert
 *  through the functions below.
 *
 *  Not thread safe; Bind() allocates, Run() and the access functions do not.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigProgramInstance
{
    public:

    /** The events of a program, the names of CRigProgramDefinition::EventConstruction and so on */
    enum ERigEvent
    {
        RIGEVENT_CONSTRUCTION = 0   ,
        RIGEVENT_FORWARD            ,
        RIGEVENT_BACKWARD           ,

        RIGEVENT_COUNT
    };
    typedef enum ERigEvent TRigEvent;

    /** How a literal is converted from the units and axes of the program to those of the skeleton */
    enum ELiteralKind
    {
        LITERALKIND_PLAIN = 0       ,       /**< as it is */
        LITERALKIND_LENGTH          ,       /**< a length (scaled) and a vector that is a position or an offset (scaled and turned) */
        LITERALKIND_DIRECTION               /**< a vector that is a direction (turned) */
    };
    typedef enum ELiteralKind TLiteralKind;

    CRigProgramInstance( void );

    ~CRigProgramInstance();

    /**
     *  Binds the program to a skeleton: makes the hierarchies and the values, creates and binds the units and runs the
     *  construction event. The problems (every reason that something failed or was left out) are added to 'problems';
     *  the result is false when a unit is unknown or cannot be bound, a link has no output behind it or the program is
     *  not valid. A bound instance is bound again by calling this function again. Allocates.
     */
    bool Bind( const TRigProgramDefinitionPtr& program, const TSkeletonDefinitionPtr& skeleton, CORE::CString::StringVector& problems );

    bool IsBound( void ) const;

    const TRigProgramDefinitionPtr& GetProgram( void ) const;

    const CSkeletonDefinition& GetSkeleton( void ) const;

    /** Items that a literal named and the skeleton lacks, units the registry lacks and other things that did not stop the bind */
    const CORE::CString::StringVector& GetWarnings( void ) const;

    /** The names of the units of the program that the registry does not have (also named in the problems of a failed Bind()) */
    const CORE::CString::StringVector& GetUnsupportedUnits( void ) const;

    /** Back to the start: the variables take their defaults, the units forget their history, the hierarchies take the bind pose and the construction event runs */
    void Reset( void );

    /** Whether a unit of the program depends on the history of runs */
    bool IsStateful( void ) const;

    /*---------------------------------------------------------------------*/
    /*  Variables                                                           */
    /*---------------------------------------------------------------------*/

    UInt32 GetVariableCount( void ) const;

    /** The index of the variable of a name, -1 for none */
    Int32 FindVariable( const CORE::CString& name ) const;

    /** The value of a variable ( 'index' below GetVariableCount() ); the game and the graph node set it before a run */
    CRigValue& GetVariableValue( UInt32 index ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    const CRigValue& GetVariableValue( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    const CORE::CString& GetVariableName( UInt32 index ) const;

    /** Sets a variable from the text of a literal of the program (in its units); false, with the reason, for unknown names and text that does not fit the type */
    bool SetVariableFromText( const CORE::CString& name, const CORE::CString& text, CORE::CString& problem );

    /*---------------------------------------------------------------------*/
    /*  Running                                                             */
    /*---------------------------------------------------------------------*/

    /** The seconds that units that integrate over time use; set before Run() */
    void SetDeltaTime( Float32 deltaTime ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    Float32 GetDeltaTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The ground for the units that trace; NULL for none. Not owned */
    void SetGroundProbe( const CIAnimationGroundProbe* probe ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    const CIAnimationGroundProbe* GetGroundProbe( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether the program lists nodes for the event */
    bool HasEvent( TRigEvent event ) const;

    /**
     *  The most iterations one run of a loop takes: a loop whose iterator gives a larger count (a corrupt array) runs this
     *  many and the hit is counted. Default 65536.
     */
    void SetMaxLoopIterations( UInt32 maxIterations ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetMaxLoopIterations( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** How many runs of a loop were cut at the maximum since the program was bound */
    UInt32 GetLoopLimitHitCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Loads the current hierarchy from 'input' (from the initial hierarchy when 'resetToInitial'), runs the units of the
     *  event in order and writes the local transforms of the current hierarchy to 'output'. 'input' and 'output' have the
     *  bone count of the skeleton; they may be the same pose. False when the event has no units or the poses do not fit;
     *  'output' is then left alone. Realtime-safe.
     */
    bool Run( TRigEvent event, const CPose& input, bool resetToInitial, CPose& output ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The hierarchy of the units: the initial or the current one */
    CRigHierarchy& GetHierarchy( bool initial ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  For the units: binding                                              */
    /*---------------------------------------------------------------------*/

    /**
     *  The value a pin of a node reads from, see the class description. 'type' is the type the unit reads (an input of
     *  another numeric type is read as a number); 'defaultText' is the literal used when the node has no such pin (NULL:
     *  the pin is required). The value stays valid for the life of the instance and, for links, changes when the unit
     *  that made it runs. False, with the reason, when the pin cannot be read as that type.
     */
    bool ResolveInput( const CRigProgramDefinition::SNode& node ,
                       const char* pin                          ,
                       TRigValueType type                       ,
                       TLiteralKind kind                        ,
                       const char* defaultText                  ,
                       const CRigValue*& value                  ,
                       CORE::CString& problem                   );

    /** The value of an output pin of the node being bound, made with the type; the pin may be linked to by nodes bound later */
    CRigValue* ResolveOutput( const CRigProgramDefinition::SNode& node, const char* pin, TRigValueType type );

    /** The value an input pin of a node is linked to as it is (no part of it); NULL for a literal or a pin the node lacks. Available when the unit that makes the value was bound before */
    const CRigValue* FindInputSource( const CRigProgramDefinition::SNode& node, const char* pin ) const;

    /**
     *  The array an input pin holds, to be changed in place by the unit (the array units work on the array they get, as
     *  in the editor): the array the pin is linked to or, for a literal, a value of its own. 'elementType' RIGVALUE_NONE
     *  accepts any element type. NULL, with the reason, when the pin is linked to something else.
     */
    CRigValue* ResolveArrayInput( const CRigProgramDefinition::SNode& node, const char* pin, TRigValueType elementType, CORE::CString& problem );

    /** Makes the output pin of the node being bound the value 'target' itself (not a copy): for outputs that are the input array or a variable */
    void AliasOutput( const CRigProgramDefinition::SNode& node, const char* pin, CRigValue* target );

    /**
     *  The value of a control or an animation channel of a control by name ("Control" or "Control.Channel"), as the game or
     *  the animation graph sets it; the slot stays valid for the life of the instance and holds 0 until it is set
     */
    Float64* AcquireControlValue( const CORE::CString& name );

    void SetControlValue( const CORE::CString& name, Float64 value );

    /**
     *  The metadata slot of an item and a name: the value stays valid for the life of the instance. A slot that was never
     *  written has the type RIGVALUE_NONE; the unit that writes it gives it its type.
     */
    CRigValue* AcquireMetadata( Int32 item, const CORE::CString& name );

    /** Adds a text to the warnings of the bind in progress once: for what a unit leaves out or approximates */
    void AddBindWarning( const CORE::CString& text );

    /** The name of an item (a bone, or an item of the hierarchy of the program), empty for none */
    CORE::CString GetItemName( Int32 item ) const;

    /** The type of an item: "Bone" for the bones of the skeleton, the type of the hierarchy of the program for the items after them ("Null", "Control", ...) */
    CORE::CString GetItemType( Int32 item ) const;

    /** The bones of the skeleton and the items of the hierarchy of the program after them */
    UInt32 GetItemCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The definition of an item after the bones (control settings and so on), NULL for a bone */
    const CRigProgramDefinition::SHierarchyItem* GetItemDefinition( Int32 item ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether the shape of a control is shown (SetControlVisibility); false for bones */
    bool IsItemVisible( Int32 item ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetItemVisible( Int32 item, bool isVisible ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The item of a name and type ("Bone", "Control", "Null", also "ERigElementType::Control"; empty for any type, bones
     *  first); an item of the name and another type when none has the type. -1 for none; a name the hierarchy lacks is added
     *  to the warnings of the bind in progress.
     */
    Int32 FindItem( const CORE::CString& name, const CORE::CString& type );

    /** The type of the value an input pin of a node holds: that of the output it is linked to, or the one its literal looks like; false for a pin the node lacks or a literal of no known form */
    bool FindInputType( const CRigProgramDefinition::SNode& node, const char* pin, TRigValueType& type );

    /** Whether the node has an input of the pin name or inputs whose names start with 'pin' and a dot */
    static bool HasInput( const CRigProgramDefinition::SNode& node, const CORE::CString& pin );

    /** The literal text of a pin that is not a link; 'fallback' when the node has no such pin or it is linked. For enumerations such as the space of a transform */
    static CORE::CString GetLiteral( const CRigProgramDefinition::SNode& node, const char* pin, const char* fallback );

    /** The bone of a name, -1 for none; a name the skeleton lacks is added to the warnings of the bind in progress */
    Int32 FindBone( const CORE::CString& name );

    /** The index of the variable of a name for a unit that binds to it; -1 for none */
    Int32 FindVariableForUnit( const CORE::CString& name ) const;

    /*---------------------------------------------------------------------*/
    /*  Units and axes of the program                                       */
    /*---------------------------------------------------------------------*/

    /** Whether the program has other units or axes than the skeleton */
    bool IsConvertingFromSource( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** A length of the units of the program in the units of the skeleton */
    Float32 ConvertLengthFromSource( Float32 length ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** A position or offset of the program in the units and axes of the skeleton */
    MATH::TFloat32Vector3D ConvertPositionFromSource( const MATH::TFloat32Vector3D& position ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** A direction of the program in the axes of the skeleton */
    MATH::TFloat32Vector3D ConvertDirectionFromSource( const MATH::TFloat32Vector3D& direction ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** A rotation of the axes of the program as a rotation in the axes of the skeleton */
    MATH::TFloat32Quaternion ConvertRotationFromSource( const MATH::TFloat32Quaternion& rotation ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** A rotation in the axes of the skeleton as a rotation of the axes of the program */
    MATH::TFloat32Quaternion ConvertRotationToSource( const MATH::TFloat32Quaternion& rotation ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CRigProgramInstance( const CRigProgramInstance& src );              /**< not implemented */
    CRigProgramInstance& operator=( const CRigProgramInstance& src );   /**< not implemented */

    class CImpl;

    private:

    CImpl* m_impl;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H ? */
