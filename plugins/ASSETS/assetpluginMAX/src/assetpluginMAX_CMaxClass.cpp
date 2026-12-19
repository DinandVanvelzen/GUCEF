/*
 *  assetpluginMAX: a class of the class directory of a 3ds Max file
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

#include "assetpluginMAX_CMaxClass.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaxClass::CMaxClass( void )
    : dllIndex( -1 )
    , classIdA( 0 )
    , classIdB( 0 )
    , superClassId( 0 )
    , name()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaxClass::Is( UInt32 superClass, UInt32 idA, UInt32 idB ) const
{GUCEF_TRACE;

    return superClass == superClassId && idA == classIdA && idB == classIdB;
}

/*-------------------------------------------------------------------------*/

bool
CMaxClass::IsOfFamily( UInt32 superClass, UInt32 idA ) const
{GUCEF_TRACE;

    return superClass == superClassId && idA == classIdA;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
