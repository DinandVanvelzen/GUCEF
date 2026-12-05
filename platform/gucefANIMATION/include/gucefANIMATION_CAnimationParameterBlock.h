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

#ifndef GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#define GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  Typed parameters addressed by index: float, int, bool, trigger, vector2 and vector3.
 *  The names are resolved to indices once, when a graph is loaded or instantiated (GetParameterIndex(),
 *  ResolveReference()); the setters and getters by index are realtime-safe and used per update. The setters by name
 *  look the name up and are meant for tools. A setter of another type than the parameter refuses the value.
 *  Floats and ints are clamped to the range of the parameter when it has one. A trigger is set by the game and cleared
 *  by whoever consumes it, or by ClearTriggers() at the end of an update.
 *  A reference addresses one number: a parameter, or one component of a vector ("direction.x"); GetValue() reads any
 *  type as a Float32 (bool and trigger as 0 or 1).
 *  The block is a building block of its own: graph definitions hold one with the defaults, every graph instance a copy.
 *  AddParameter() and Deserialize() allocate.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationParameterBlock
{
    public:

    static const UInt32 InvalidIndex = 0xFFFFFFFF;

    /** What a parameter is */
    struct GUCEF_ANIMATION_PUBLIC_CPP SParameterInfo
    {
        CORE::CString name;
        TAnimationParameterType type;
        Float32 defaultValue[ 3 ];          /**< float, vector components; int and bool as numbers */
        Float32 minimum;                    /**< floats and ints, when hasRange */
        Float32 maximum;
        bool hasRange;
        bool worldSpace;                    /**< vector3 given in world space ("space": "world") */

        SParameterInfo( void );
    };

    /** One number of the block: a parameter, or a component of a vector parameter */
    struct GUCEF_ANIMATION_PUBLIC_CPP SReference
    {
        UInt32 index;                       /**< InvalidIndex for none */
        UInt32 component;                   /**< 0, 1 or 2 ( x, y, z ) */

        SReference( void );
        bool IsValid( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    };

    CAnimationParameterBlock( void );

    void Clear( void );

    /**
     *  Adds a parameter with its default value. Allocates.
     *
     *  @return the index, InvalidIndex for an empty or repeated name, a name with a '.', an invalid type, a range with
     *          the minimum above the maximum or a value that is not finite
     */
    UInt32 AddParameter( const SParameterInfo& info );

    UInt32 GetParameterCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'index' must be below GetParameterCount() */
    const SParameterInfo& GetParameterInfo( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    TAnimationParameterType GetType( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** InvalidIndex when there is no parameter of that name */
    UInt32 GetParameterIndex( const CORE::CString& name ) const;

    /**
     *  Resolves "name" or "name.x", "name.y", "name.z" (vectors). A vector named without a component is its x.
     *  False for an unknown name, a component of a scalar parameter or one the vector does not have.
     */
    bool ResolveReference( const CORE::CString& text, SReference& reference ) const;

    /** The text of a reference as ResolveReference() reads it */
    CORE::CString GetReferenceText( const SReference& reference ) const;

    /*---------------------------------------------------------------------*/
    /*  By index: false for an index out of range or another type          */
    /*---------------------------------------------------------------------*/

    bool SetFloat( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    Float32 GetFloat( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool SetInt( UInt32 index, Int32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    Int32 GetInt( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool SetBool( UInt32 index, bool value ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool GetBool( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool SetTrigger( UInt32 index ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool ResetTrigger( UInt32 index ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool IsTriggerSet( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether a trigger was set since the last ClearTriggers() or AgeTriggers(), not kept from an update before */
    bool IsTriggerFresh( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool SetVector2( UInt32 index, Float32 x, Float32 y ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool SetVector3( UInt32 index, Float32 x, Float32 y, Float32 z ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    /** The components of a vector parameter; z is 0 for a vector2 */
    bool GetVector( UInt32 index, Float32& x, Float32& y, Float32& z ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The number a reference addresses, of any type; 0 for an invalid reference */
    Float32 GetValue( const SReference& reference ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  By name, for tools                                                 */
    /*---------------------------------------------------------------------*/

    bool SetFloat( const CORE::CString& name, Float32 value );
    bool SetInt( const CORE::CString& name, Int32 value );
    bool SetBool( const CORE::CString& name, bool value );
    bool SetTrigger( const CORE::CString& name );
    bool SetVector2( const CORE::CString& name, Float32 x, Float32 y );
    bool SetVector3( const CORE::CString& name, Float32 x, Float32 y, Float32 z );

    /**
     *  Copies the values (not the definitions) of a block with the same parameters, triggers included; false, with
     *  nothing copied, when the blocks differ in their parameter count
     */
    bool CopyValuesFrom( const CAnimationParameterBlock& other ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Every parameter to its default, every trigger cleared */
    void ResetToDefaults( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void ClearTriggers( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The end of an update that keeps unused triggers for one more update: a trigger set since the last call stays set
     *  (no longer fresh), one kept from before is cleared
     */
    void AgeTriggers( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Writes the parameters as the children of an array node: objects with name, type, default, min, max and space,
     *  as in the "parameters" member of a graph file
     */
    bool Serialize( CORE::CDataNode& arrayNode ) const;

    /** Reads the form Serialize() writes; false, with the reason, leaves the block unchanged */
    bool Deserialize( const CORE::CDataNode& arrayNode, CORE::CString& problem );

    private:

    typedef GUCEF::vector< SParameterInfo > TInfoVector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::map< CORE::CString, UInt32 > TIndexMap;

    bool IsOfType( UInt32 index, TAnimationParameterType type ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    Float32 ClampToRange( UInt32 index, Float32 value ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    TInfoVector m_infos;
    TIndexMap m_indices;
    TFloat32Vector m_values;            /**< three per parameter: float and vector components */
    TInt32Vector m_integers;            /**< one per parameter: int, bool and trigger */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H ? */
