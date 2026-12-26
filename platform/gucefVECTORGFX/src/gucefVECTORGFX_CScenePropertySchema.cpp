/*
 *  gucefVECTORGFX: the properties of a type of elements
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEVALUE_H
#include "gucefVECTORGFX_CSceneValue.h"
#define GUCEF_VECTORGFX_CSCENEVALUE_H
#endif /* GUCEF_VECTORGFX_CSCENEVALUE_H ? */

#include "gucefVECTORGFX_CScenePropertySchema.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CScenePropertySchema::CScenePropertySchema( void )
    : m_properties()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CScenePropertySchema::~CScenePropertySchema()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CScenePropertySchema::Add( const CScenePropertyDescriptor& descriptor )
{GUCEF_TRACE;

    m_properties.push_back( descriptor );
}

/*-------------------------------------------------------------------------*/

const CScenePropertyDescriptor*
CScenePropertySchema::Find( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_properties.size(); ++i )
        if ( m_properties[ i ].GetName() == name )
            return &m_properties[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const TScenePropertyDescriptorVector&
CScenePropertySchema::GetProperties( void ) const
{GUCEF_TRACE;

    return m_properties;
}

/*-------------------------------------------------------------------------*/

bool
CScenePropertySchema::IsValidValue( const CORE::CString& name, const CSceneValue& value, CORE::CString& reason ) const
{GUCEF_TRACE;

    const CScenePropertyDescriptor* descriptor = Find( name );
    if ( GUCEF_NULL == descriptor || SCENEVALUETYPE_NONE == value.GetType() )
        return true;
    if ( value.GetType() != descriptor->GetType() )
    {
        reason = "The value of \"" + name + "\" has to be of the type " + SceneValueTypeToString( descriptor->GetType() );
        return false;
    }
    if ( SCENEVALUETYPE_NUMBER == descriptor->GetType() && descriptor->GetMaximum() > descriptor->GetMinimum() &&
         ( value.GetNumber() < descriptor->GetMinimum() || value.GetNumber() > descriptor->GetMaximum() ) )
    {
        reason = "The value of \"" + name + "\" has to be from " + CSceneValue::FromNumber( descriptor->GetMinimum() ).ToText() +
                 " to " + CSceneValue::FromNumber( descriptor->GetMaximum() ).ToText();
        return false;
    }
    if ( SCENEVALUETYPE_TEXT == descriptor->GetType() && !descriptor->GetChoices().empty() )
    {
        const CORE::CString text = value.GetText();
        for ( size_t i=0; i<descriptor->GetChoices().size(); ++i )
            if ( descriptor->GetChoices()[ i ] == text )
                return true;
        reason = "\"" + text + "\" is not one of the choices of \"" + name + "\"";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
