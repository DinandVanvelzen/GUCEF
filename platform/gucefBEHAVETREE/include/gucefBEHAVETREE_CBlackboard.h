/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBLACKBOARD_H
#define GUCEF_BEHAVETREE_CBLACKBOARD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CEVENT_H
#include "CEvent.h"
#define GUCEF_CORE_CEVENT_H
#endif /* GUCEF_CORE_CEVENT_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#include "gucefBEHAVETREE_CBlackboardDefinition.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDVALUE_H
#include "gucefBEHAVETREE_CBlackboardValue.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDVALUE_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDVALUE_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDKEYCHANGEDEVENTDATA_H
#include "gucefBEHAVETREE_CBlackboardKeyChangedEventData.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDKEYCHANGEDEVENTDATA_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDKEYCHANGEDEVENTDATA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The values of the keys of a blackboard definition: the memory of one agent that a behavior tree reads and writes.
 *
 *  The value of a key is its initial value, or not set until it is written when the definition gives it none. Every change of a value counts up the change counter of the key
 *  and sends KeyChangedEvent with a CBlackboardKeyChangedEventData; writing the value a key already holds changes nothing.
 *  The notification is delivered to the observers in the thread that writes the value.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBlackboard : public CORE::CNotifier
{
    public:

    static const CORE::CEvent KeyChangedEvent;      /**< eventdata = CBlackboardKeyChangedEventData */

    /** The definition has to be merged with the definition of its parent first, see CBlackboardDefinition::MergeParent() */
    explicit CBlackboard( const CBlackboardDefinition& definition );

    virtual ~CBlackboard();

    const CBlackboardDefinition& GetDefinition( void ) const;

    UInt32 GetKeyCount( void ) const;

    bool FindKeyIndex( const CString& name, UInt32& index ) const;

    const CBlackboardKeyDefinition& GetKeyDefinition( const UInt32 index ) const;

    /** @return the value, GUCEF_NULL for a key that does not exist */
    const CBlackboardValue* GetValue( const UInt32 index ) const;

    const CBlackboardValue* GetValue( const CString& name ) const;

    /** The number of times the value of the key changed since the blackboard was made */
    UInt32 GetChangeCounter( const UInt32 index ) const;

    bool IsSet( const CString& name ) const;

    /** Writes the value, false when the key does not exist or the type of the value is not the type of the key */
    bool SetValue( const UInt32 index, const CBlackboardValue& value );

    bool SetValue( const CString& name, const CBlackboardValue& value );

    /** Makes the value of the key not set */
    bool ClearValue( const CString& name );

    /** Writes the value of an int key or an enum key */
    bool SetInt( const CString& name, const Int32 value );

    bool SetFloat( const CString& name, const Float32 value );

    bool SetBool( const CString& name, const bool value );

    /** Writes the value of a string key, a name key or a class key */
    bool SetString( const CString& name, const CString& value );

    bool SetObject( const CString& name, const UInt64 objectId );

    bool SetVector( const CString& name, const MATH::TFloat32Vector3D& value );

    bool SetRotator( const CString& name, const CBlackboardValue::TRotator& value );

    /** Reads the value of an int key or an enum key, false when the key does not exist, has another type or is not set */
    bool GetInt( const CString& name, Int32& value ) const;

    bool GetFloat( const CString& name, Float32& value ) const;

    bool GetBool( const CString& name, bool& value ) const;

    bool GetString( const CString& name, CString& value ) const;

    bool GetObject( const CString& name, UInt64& objectId ) const;

    bool GetVector( const CString& name, MATH::TFloat32Vector3D& value ) const;

    bool GetRotator( const CString& name, CBlackboardValue::TRotator& value ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBlackboard( const CBlackboard& src );                  /**< not implemented, no need */
    CBlackboard& operator=( const CBlackboard& src );       /**< not implemented, no need */

    const CBlackboardValue* GetTypedValue( const CString& name, const TBlackboardKeyType first, const TBlackboardKeyType second, const TBlackboardKeyType third ) const;

    bool SetTypedValue( const CString& name, const TBlackboardKeyType first, const TBlackboardKeyType second, const TBlackboardKeyType third, CBlackboardValue& value );

    typedef GUCEF::vector< CBlackboardValue >       TValueVector;
    typedef GUCEF::vector< UInt32 >                 TCounterVector;
    typedef GUCEF::map< CString, UInt32 >           TKeyIndexMap;

    CBlackboardDefinition m_definition;
    TValueVector m_values;
    TCounterVector m_changeCounters;
    TKeyIndexMap m_keyIndex;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBLACKBOARD_H ? */
