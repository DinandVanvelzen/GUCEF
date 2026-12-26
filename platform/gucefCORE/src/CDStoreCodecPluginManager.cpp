/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"           /* C++ string utils */
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"                /* file handling utils */
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"       /* registry for dstore codecs */
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"          /* node for data storage */
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDSTORECODECPLUGIN_H
#include "CDStoreCodecPlugin.h"
#define GUCEF_CORE_CDSTORECODECPLUGIN_H
#endif /* GUCEF_CORE_CDSTORECODECPLUGIN_H ? */

#ifndef GUCEF_CORE_CDATADRIVENDSTORECODECFACTORY_H
#include "gucefCORE_CDataDrivenDStoreCodecFactory.h"
#define GUCEF_CORE_CDATADRIVENDSTORECODECFACTORY_H
#endif /* GUCEF_CORE_CDATADRIVENDSTORECODECFACTORY_H ? */

#ifndef GUCEF_CORE_CPLUGINFACTORYADAPTERFORDATADRIVENDSTORECODEC_H
#include "gucefCORE_CPluginFactoryAdapterForDataDrivenDStoreCodec.h"
#define GUCEF_CORE_CPLUGINFACTORYADAPTERFORDATADRIVENDSTORECODEC_H
#endif /* GUCEF_CORE_CPLUGINFACTORYADAPTERFORDATADRIVENDSTORECODEC_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#include "CDStoreCodecPluginManager.h"  /* definition of the class implemented here */

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CEvent CDStoreCodecPluginManager::DStoreCodecRegisteredEvent = "GUCEF::CORE::CDStoreCodecPluginManager::DStoreCodecRegisteredEvent";
const CEvent CDStoreCodecPluginManager::DStoreCodecUnregisteredEvent = "GUCEF::CORE::CDStoreCodecPluginManager::DStoreCodecUnregisteredEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CDStoreCodecPluginManager::RegisterEvents( void )
{GUCEF_TRACE;

    DStoreCodecRegisteredEvent.Initialize();
    DStoreCodecUnregisteredEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CDStoreCodecPluginManager::CDStoreCodecPluginManager( void )
    : CPluginManager()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CDStoreCodecPluginManager::~CDStoreCodecPluginManager()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
CDStoreCodecPluginManager::GetPluginType( void ) const
{GUCEF_TRACE;

    return "GucefDataStoreCodecPlugin";
}

/*-------------------------------------------------------------------------*/

CDStoreCodecPluginManager::TDStoreCodecPluginPtr
CDStoreCodecPluginManager::GetCodec( const CString& codectype ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );

    TDStoreCodecPluginSet::const_iterator i = _codecs.begin();
    while ( i != _codecs.end() )
    {
        if ( (*i)->GetTypeName() == codectype )
        {
            return (*i);
        }
        ++i;
    }
    return TDStoreCodecPluginPtr();
}

/*-------------------------------------------------------------------------*/

TPluginPtr
CDStoreCodecPluginManager::RegisterPlugin( void* modulePtr                   ,
                                           TPluginMetaDataPtr pluginMetaData )
{GUCEF_TRACE;

    TDStoreCodecPluginPtr plugin( GUCEF_NEW CDStoreCodecPlugin() );
    if ( plugin->Link( modulePtr      ,
                       pluginMetaData ) )
    {
        if ( CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryRegister( plugin->GetTypeName(), plugin ) )
        {
            if ( plugin->IsCodecTypeDataDriven() )
            {
                // Register the concrete factory for the codec with the abstract data driven codec factory
                // this allows data driven instances to be created, which represent derivations of the codec able to perform the actual work
                CCoreGlobal::Instance()->GetDataDrivenDStoreCodecFactory().RegisterConcreteFactory( plugin->GetTypeName(), plugin->GetDataDrivenCodecFactory() );
            }
            
            NotifyObservers( DStoreCodecRegisteredEvent );
            return plugin.StaticCast< CIPlugin >();
        }
    }

    return TPluginPtr();
}

/*-------------------------------------------------------------------------*/

bool
CDStoreCodecPluginManager::UnregisterPlugin( TPluginPtr plugin )
{GUCEF_TRACE;

    
    TDStoreCodecPluginPtr codecPlugin = plugin.StaticCast< CDStoreCodecPlugin >();
    if ( codecPlugin.IsNULL() )
        return false;

    if ( codecPlugin->IsCodecTypeDataDriven() )
    {
        // ensure that the concrete codec factory is unregistered from the abstract data driven codec factory
        // We dont want any more derivations of the codec to be created
        CCoreGlobal::Instance()->GetDataDrivenDStoreCodecFactory().UnregisterConcreteFactory( codecPlugin->GetTypeName() );
    }

    // unregister from the registry
    CCoreGlobal::Instance()->GetDStoreCodecRegistry().Unregister( codecPlugin->GetTypeName() );

    // Before the unlink: whoever holds the codec lets go of it while it still works
    NotifyObservers( DStoreCodecUnregisteredEvent );

    // Now unlink the plugin
    return codecPlugin->Unlink();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
