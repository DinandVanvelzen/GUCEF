/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H
#include "pluginglueOGRENEXT_COgreNextTerrainFactories.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextTerrainFactories::TFactoryVector&
COgreNextTerrainFactories::GetAll( void )
{GUCEF_TRACE;

    static TFactoryVector factories;
    return factories;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainFactories::Add( CIOgreNextTerrainFactory& factory )
{GUCEF_TRACE;

    Remove( factory );
    GetAll().push_back( &factory );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainFactories::Remove( CIOgreNextTerrainFactory& factory )
{GUCEF_TRACE;

    TFactoryVector& factories = GetAll();
    for ( size_t i=factories.size(); i>0; --i )
        if ( &factory == factories[ i-1 ] )
            factories.erase( factories.begin() + ( i-1 ) );
}

/*-------------------------------------------------------------------------*/

CIOgreNextTerrainFactory*
COgreNextTerrainFactories::Get( void )
{GUCEF_TRACE;

    const TFactoryVector& factories = GetAll();
    return factories.empty() ? GUCEF_NULL : factories.back();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
