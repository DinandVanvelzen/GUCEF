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

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTYSCHEMA_H
#define GUCEF_VECTORGFX_CSCENEPROPERTYSCHEMA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTYDESCRIPTOR_H
#include "gucefVECTORGFX_CScenePropertyDescriptor.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTYDESCRIPTOR_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTYDESCRIPTOR_H ? */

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

class CSceneValue;

/*-------------------------------------------------------------------------*/

/** The properties of a type of elements. It feeds the inspector, the file and the checks of values. */
class GUCEF_VECTORGFX_PUBLIC_CPP CScenePropertySchema
{
    public:

    CScenePropertySchema( void );

    ~CScenePropertySchema();

    void Add( const CScenePropertyDescriptor& descriptor );

    const CScenePropertyDescriptor* Find( const CORE::CString& name ) const;

    const TScenePropertyDescriptorVector& GetProperties( void ) const;

    /** A property that the schema does not have is valid */
    bool IsValidValue( const CORE::CString& name, const CSceneValue& value, CORE::CString& reason ) const;

    private:

    TScenePropertyDescriptorVector m_properties;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEPROPERTYSCHEMA_H ? */
