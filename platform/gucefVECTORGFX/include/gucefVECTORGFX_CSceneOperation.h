/*
 *  gucefVECTORGFX: a change of a scene document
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

#ifndef GUCEF_VECTORGFX_CSCENEOPERATION_H
#define GUCEF_VECTORGFX_CSCENEOPERATION_H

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

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_ESCENETYPES_H
#include "gucefVECTORGFX_ESceneTypes.h"
#define GUCEF_VECTORGFX_ESCENETYPES_H
#endif /* GUCEF_VECTORGFX_ESCENETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEVALUE_H
#include "gucefVECTORGFX_CSceneValue.h"
#define GUCEF_VECTORGFX_CSCENEVALUE_H
#endif /* GUCEF_VECTORGFX_CSCENEVALUE_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSceneOperation; typedef GUCEF::vector< CSceneOperation > TSceneOperationList;

/**
 *  A change of a scene document: every change is one. It carries its author, a clock and the revision it was based on, so
 *  that documents with several authors merge to one result: of two values of a property the one with the higher ( clock,
 *  client ) stays.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneOperation
{
    public:

    CSceneOperation( void );

    TSceneOperationType GetType( void ) const { return m_type; }
    void SetType( TSceneOperationType value ) { m_type = value; }

    UInt64 GetElementId( void ) const { return m_elementId; }
    void SetElementId( UInt64 value ) { m_elementId = value; }

    /** Of an element that is made */
    const CORE::CString& GetTypeId( void ) const { return m_typeId; }
    void SetTypeId( const CORE::CString& value ) { m_typeId = value; }

    UInt32 GetTypeVersion( void ) const { return m_typeVersion; }
    void SetTypeVersion( UInt32 value ) { m_typeVersion = value; }

    const CORE::CString& GetProperty( void ) const { return m_property; }
    void SetProperty( const CORE::CString& value ) { m_property = value; }

    /** The new value, the type none removes the property */
    const CSceneValue& GetValue( void ) const { return m_value; }
    void SetValue( const CSceneValue& value ) { m_value = value; }

    /** Set when the operation is applied */
    const CSceneValue& GetPreviousValue( void ) const { return m_previousValue; }
    void SetPreviousValue( const CSceneValue& value ) { m_previousValue = value; }

    /** Of create: the element with its properties; of delete: the elements that went, set when it is applied */
    const TSceneElementVector& GetElements( void ) const { return m_elements; }
    TSceneElementVector& GetElements( void ) { return m_elements; }
    void SetElements( const TSceneElementVector& value ) { m_elements = value; }

    /** Of a batch */
    const TSceneOperationList& GetOperations( void ) const { return m_operations; }
    TSceneOperationList& GetOperations( void ) { return m_operations; }

    /** Of a batch: for the undo menu */
    const CORE::CString& GetLabel( void ) const { return m_label; }
    void SetLabel( const CORE::CString& value ) { m_label = value; }

    UInt64 GetOperationId( void ) const { return m_operationId; }
    void SetOperationId( UInt64 value ) { m_operationId = value; }

    UInt32 GetClientId( void ) const { return m_clientId; }
    void SetClientId( UInt32 value ) { m_clientId = value; }

    UInt64 GetClock( void ) const { return m_clock; }
    void SetClock( UInt64 value ) { m_clock = value; }

    UInt64 GetBaseRevision( void ) const { return m_baseRevision; }
    void SetBaseRevision( UInt64 value ) { m_baseRevision = value; }

    static CSceneOperation MakeCreate( const CSceneElement& element );

    static CSceneOperation MakeSet( UInt64 elementId, const CORE::CString& property, const CSceneValue& value );

    /** The element with its children; connectors to them are removed by the board, in the same batch */
    static CSceneOperation MakeDelete( UInt64 elementId );

    static CSceneOperation MakeBatch( const CORE::CString& label );

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    TSceneOperationType m_type;
    UInt64 m_elementId;
    CORE::CString m_typeId;
    UInt32 m_typeVersion;
    CORE::CString m_property;
    CSceneValue m_value;
    CSceneValue m_previousValue;
    TSceneElementVector m_elements;
    TSceneOperationList m_operations;
    CORE::CString m_label;
    UInt64 m_operationId;
    UInt32 m_clientId;
    UInt64 m_clock;
    UInt64 m_baseRevision;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CSceneOperation > TSceneOperationVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEOPERATION_H ? */
