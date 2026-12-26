/*
 *  assetcookerOGRECOMMON: shared by the asset cookers of the Ogre lines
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

#ifndef GUCEF_INPUT_CINPUTBINDINGSET_H
#include "gucefINPUT_CInputBindingSet.h"
#define GUCEF_INPUT_CINPUTBINDINGSET_H
#endif /* GUCEF_INPUT_CINPUTBINDINGSET_H ? */

#include "assetcookerOGRECOMMON_CInputCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CInputCook::CInputCook( void )
    : CIDataObjectCookStep()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputCook::~CInputCook()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CInputCook::GetKind( void ) const
{GUCEF_TRACE;

    return ASSETCONVERTER::CAssetDataObject::KindInputActions;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CInputCook::GetFileExtension( void ) const
{GUCEF_TRACE;

    // "gupinput"
    return INPUT::CInputBindingSet::FormatName;
}

/*-------------------------------------------------------------------------*/

bool
CInputCook::Cook( const ASSETCONVERTER::CAssetDataObject& object, const CORE::CString& fileName, const CORE::CString::StringVector& references, CDataObjectCookContext& context )
{GUCEF_TRACE;

    INPUT::CInputBindingSet set;
    if ( !set.LoadConfig( object.m_payload ) )
    {
        context.GetReport().AddError( context.GetSourceName(), object.m_name, "the payload is not a document of input bindings" );
        return false;
    }
    CORE::CString problem;
    if ( !set.Validate( problem ) )
    {
        context.GetReport().AddError( context.GetSourceName(), object.m_name, "the input bindings are not consistent: " + problem );
        return false;
    }
    CORE::CDataNode document( "document", GUCEF_DATATYPE_OBJECT );
    if ( !set.SaveConfig( document ) )
    {
        context.GetReport().AddError( context.GetSourceName(), object.m_name, "the input bindings cannot be written" );
        return false;
    }
    return context.WriteDocument( fileName, document, references );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
