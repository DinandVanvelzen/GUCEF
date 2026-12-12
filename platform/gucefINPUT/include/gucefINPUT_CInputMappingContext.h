/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CINPUTMAPPINGCONTEXT_H
#define GUCEF_INPUT_CINPUTMAPPINGCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CINPUTMAPPING_H
#include "gucefINPUT_CInputMapping.h"
#define GUCEF_INPUT_CINPUTMAPPING_H
#endif /* GUCEF_INPUT_CINPUTMAPPING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A set of mappings that is switched on and off as one, for example the controls of a character
 *  or of a vehicle. Contexts that are on are evaluated from the highest priority to the lowest.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputMappingContext
{
    public:

    typedef GUCEF::vector< CInputMapping > TMappingVector;

    CInputMappingContext( void );

    explicit CInputMappingContext( const CString& name, const Int32 priority = 0 );

    bool Deserialize( const CORE::CDataNode& node );

    bool Serialize( CORE::CDataNode& node ) const;

    void AddMapping( const CInputMapping& mapping );

    /** Convenience for the common mapping of a control to an action without modifiers or triggers */
    void AddMapping( const CString& actionName, const CInputControlPath& control );

    /** The mappings that name the given action */
    TMappingVector FindMappings( const CString& actionName ) const;

    bool operator==( const CInputMappingContext& other ) const;

    bool operator!=( const CInputMappingContext& other ) const;

    CString name;
    Int32 priority;             /**< higher is evaluated first, 0 */
    TMappingVector mappings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTMAPPINGCONTEXT_H ? */
