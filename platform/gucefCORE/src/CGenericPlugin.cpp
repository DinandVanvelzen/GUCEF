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

#include <string.h>

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_CORE_GENERICPLUGINAPI_H
#include "gucefCORE_GenericPluginAPI.h"
#define GUCEF_CORE_GENERICPLUGINAPI_H
#endif /* GUCEF_CORE_GENERICPLUGINAPI_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "CGenericPlugin.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

enum TGenericPluginFuncPtrType
{
    GPLUGINFUNCPTR_LOAD                   ,
    GPLUGINFUNCPTR_UNLOAD                 ,
    GPLUGINFUNCPTR_VERSION                ,
    GPLUGINFUNCPTR_COPYRIGHT              ,
    GPLUGINFUNCPTR_DESCRIPTION            ,
    GPLUGINFUNCPTR_LINKBACKMODULEDEPS     ,   /* optional */

    GPLUGINFUNCPTR_COUNT
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CGenericPlugin::CGenericPlugin( void )
    : CIPlugin()             ,
      m_moduleHandle( GUCEF_NULL ) ,
      m_modulePath()         ,
      m_params()             ,
      m_metaData()
{GUCEF_TRACE;

    memset( m_funcPointers, 0, sizeof( m_funcPointers ) );
}

/*-------------------------------------------------------------------------*/

CGenericPlugin::~CGenericPlugin()
{GUCEF_TRACE;

    Unlink();
}

/*-------------------------------------------------------------------------*/

void
CGenericPlugin::SetPluginParams( const CValueList& pluginParams )
{GUCEF_TRACE;

    m_params = pluginParams; 
}

/*-------------------------------------------------------------------------*/

const CValueList&
CGenericPlugin::GetPluginParams( void ) const
{GUCEF_TRACE;

    return m_params;
}

/*-------------------------------------------------------------------------*/

TPluginMetaDataPtr
CGenericPlugin::GetMetaData( void ) const
{GUCEF_TRACE;

    return m_metaData;
}

/*-------------------------------------------------------------------------*/

void*
CGenericPlugin::GetModulePointer( void )
{GUCEF_TRACE;

    return m_moduleHandle;
}

/*-------------------------------------------------------------------------*/

bool
CGenericPlugin::Link( void* modulePtr                   ,
                      TPluginMetaDataPtr pluginMetaData )
{GUCEF_TRACE;

    if ( IsLoaded() ) 
        return false;
    
    m_moduleHandle = modulePtr;
    if ( GUCEF_NULL != m_moduleHandle )
    {
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "GenericPlugin: Linking API using module pointer: " + PointerToString( modulePtr ) );
            
        // We have now successfully loaded the module itself
        // We will now try to lookup the function pointers
        // A module of another plugin type can be linked against a generic plugin: the functions of that one are not its own
        const CString loadFunctionName( "GUCEFPlugin_Load" );
        const TAnyPointer loadFunction = GetFunctionAddress( m_moduleHandle                ,
                                                             loadFunctionName              ,
                                                             sizeof(UInt32)+sizeof(char**) );
        if ( GUCEF_NULL != loadFunction.funcPtr && !IsFunctionOfModule( m_moduleHandle, loadFunctionName, loadFunction ) )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "CGenericPlugin: Module " << PointerToString( modulePtr ) << " is not a generic plugin, it is linked against one" );
            m_moduleHandle = GUCEF_NULL;
            return false;
        }
        m_funcPointers[ GPLUGINFUNCPTR_LOAD ] = loadFunction.funcPtr;
        m_funcPointers[ GPLUGINFUNCPTR_UNLOAD ] = GetFunctionAddress( m_moduleHandle       ,
                                                                      "GUCEFPlugin_Unload" ,
                                                                      0                    ).funcPtr;
        m_funcPointers[ GPLUGINFUNCPTR_VERSION ] = GetFunctionAddress( m_moduleHandle           ,
                                                                       "GUCEFPlugin_GetVersion" ,
                                                                       sizeof( TVersion* )      ).funcPtr;
        m_funcPointers[ GPLUGINFUNCPTR_DESCRIPTION ] = GetFunctionAddress( m_moduleHandle               ,
                                                                           "GUCEFPlugin_GetDescription" ,
                                                                           0                            ).funcPtr;

        m_funcPointers[ GPLUGINFUNCPTR_COPYRIGHT ] = GetFunctionAddress( m_moduleHandle             ,
                                                                         "GUCEFPlugin_GetCopyright" ,
                                                                         0                          ).funcPtr;

        // Optional export — may be absent in older plugins
        m_funcPointers[ GPLUGINFUNCPTR_LINKBACKMODULEDEPS ] = GetFunctionAddress( m_moduleHandle                           ,
                                                                                  "GUCEFPlugin_GetLinkBackModuleDependencies" ,
                                                                                  0                                          ).funcPtr;

        // Verify that all mandatory function pointers are loaded correctly
        if ( ( GUCEF_NULL != m_funcPointers[ GPLUGINFUNCPTR_LOAD ] )        &&
             ( GUCEF_NULL != m_funcPointers[ GPLUGINFUNCPTR_UNLOAD ] )      &&
             ( GUCEF_NULL != m_funcPointers[ GPLUGINFUNCPTR_VERSION ] )     &&
             ( GUCEF_NULL != m_funcPointers[ GPLUGINFUNCPTR_DESCRIPTION ] ) &&
             ( GUCEF_NULL != m_funcPointers[ GPLUGINFUNCPTR_COPYRIGHT ] )    )
        {
            // Make the module parameter list
            const char** argv = GUCEF_NULL;
            UInt32 argc = m_params.GetKeyCount();
            if ( argc > 0 )
            {
                argv = GUCEF_NEW const char*[ argc ];
                for ( UInt32 i=0; i<argc; ++i )
                {
                    CString keyValuePair = m_params.GetPair( i );
                    argv[ i ] = GUCEF_NEW char[ ( keyValuePair.ByteSize() > 0 ? keyValuePair.ByteSize() - 1 : 0 )+1 ];
                    memcpy( (void*)argv[ i ], keyValuePair.C_String(), ( keyValuePair.ByteSize() > 0 ? keyValuePair.ByteSize() - 1 : 0 )+1 );
                } 
            }
            
            bool loadInvokeSucces = true;
            Int32 loadStatus = 0;
            try
            {
                // Call the module's Load()
                loadStatus = reinterpret_cast< TGUCEFGENERICPLUGFPTR_Load >( m_funcPointers[ GPLUGINFUNCPTR_LOAD ] )( argc, argv );
            }
            // the meta data of this object is only made once the load succeeded, the given meta data names the module
            catch ( const timeout_exception& )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "GenericPlugin:Link: Timeout Exception while invoking Load on plugin " + 
                    pluginMetaData->GetModuleFilename() + " with module address " + PointerToString( m_moduleHandle ) );
                loadInvokeSucces = false;
            }
            catch ( const std::exception& e )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "GenericPlugin:Link: Std Exception while invoking Load on plugin " + 
                    pluginMetaData->GetModuleFilename() + " with module address " + PointerToString( m_moduleHandle ) + ". what: " + CString( e.what() ) );
                loadInvokeSucces = false;
            }
            catch ( ... )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "GenericPlugin:Link: Unknown exception while invoking Load on plugin " + 
                    pluginMetaData->GetModuleFilename() + " with module address " + PointerToString( m_moduleHandle ) );
                loadInvokeSucces = false;
            }                                                                           
            
            // Cleanup the module parameter list
            if ( argc > 0 )
            {
                for ( UInt32 i=0; i<argc; ++i )
                {
                    delete[] argv[ i ];
                }
                delete[] argv;
                argv = GUCEF_NULL;
            }
                
            // Check whether the load was successfull
            if ( loadInvokeSucces && loadStatus > 0 )
            {
                // We have loaded & linked our plugin module
                GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "GenericPlugin: Successfully loaded module and invoked Load() which returned status " + 
                        Int32ToString( loadStatus  ) + " using module: " + PointerToString( modulePtr ) );

                // Copy the given metadata and update it with info from the actual module
                m_metaData = TPluginMetaDataStoragePtr( GUCEF_NEW CPluginMetaData( *pluginMetaData ) );
                m_metaData->SetDescription( GetDescription() );
                m_metaData->SetCopyright( GetCopyright() );
                m_metaData->SetVersion( GetVersion() );
                // Generic plugins always have this type; ensure it is set in the stored metadata
                // even when loaded via trial-and-error (where the incoming metadata has no type).
                m_metaData->SetPluginType( "GucefGenericPlugin" );

                // If the plugin exports the optional LinkBack dependencies function, use its
                // return value to supplement or override whatever was set in the config metadata.
                // The hardcoded list from the binary is authoritative over the config.
                if ( GUCEF_NULL != m_funcPointers[ GPLUGINFUNCPTR_LINKBACKMODULEDEPS ] )
                {
                    const char* linkBackDeps = reinterpret_cast< TGUCEFGENERICPLUGFPTR_GetLinkBackModuleDependencies >(
                            m_funcPointers[ GPLUGINFUNCPTR_LINKBACKMODULEDEPS ] )();
                    if ( GUCEF_NULL != linkBackDeps && '\0' != linkBackDeps[ 0 ] )
                    {
                        m_metaData->SetAllLinkBackModules( CString( linkBackDeps ) );
                        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "GenericPlugin: Plugin declared LinkBack module dependencies: " + CString( linkBackDeps ) );
                    }
                }

                return true;
            }
            else
            if ( loadInvokeSucces )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "GenericPlugin: Failed load module because Load returned an error state (" + 
                                                        Int32ToString( loadStatus ) + ") with module: " + PointerToString( modulePtr ) );

                // Call the module's Unload(), it is not used after this whatever Unload() does
                try
                {
                    reinterpret_cast< TGUCEFGENERICPLUGFPTR_Unload >( m_funcPointers[ GPLUGINFUNCPTR_UNLOAD ] )();
                }
                catch ( ... )
                {
                    GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "GenericPlugin: Exception while invoking Unload after a failed Load with module: " + PointerToString( modulePtr ) );
                }
            }
                
        }
        else
        if ( ( GUCEF_NULL == m_funcPointers[ GPLUGINFUNCPTR_LOAD ] )        &&
             ( GUCEF_NULL == m_funcPointers[ GPLUGINFUNCPTR_UNLOAD ] )      &&
             ( GUCEF_NULL == m_funcPointers[ GPLUGINFUNCPTR_VERSION ] )     &&
             ( GUCEF_NULL == m_funcPointers[ GPLUGINFUNCPTR_DESCRIPTION ] ) &&
             ( GUCEF_NULL == m_funcPointers[ GPLUGINFUNCPTR_COPYRIGHT ] )    )
        {
            // Not an error here: a module without a given type is offered to every plugin manager, and the plugin
            // control reports a module that none, or not the one of its given type, takes
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "CGenericPlugin: Module " << PointerToString( modulePtr ) << " is not a generic plugin, it has none of its exports" );
        }
        else
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CGenericPlugin: Failed to locate the required exports in module: " + PointerToString( modulePtr ) );
        }

        // We failed to link the functions :(
        memset( m_funcPointers, 0, sizeof( m_funcPointers ) );
        m_moduleHandle = GUCEF_NULL;
        return false;
    }

    // Unloading->Loading must be done explicitly
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGenericPlugin::Unlink( void )
{GUCEF_TRACE;

    if ( IsLoaded() )
    {
        // A plugin whose Unload() fails is unlinked all the same: the module is unloaded after this, so nothing may
        // call into it again, also not this object's destructor. The failure is logged
        try
        {
            // Call the module's Unload()
            reinterpret_cast< TGUCEFGENERICPLUGFPTR_Unload >( m_funcPointers[ GPLUGINFUNCPTR_UNLOAD ] )();
        }
        catch ( const timeout_exception& )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CGenericPlugin:Unlink: Timeout Exception while invoking Unload on plugin " + 
                m_metaData->GetModuleFilename() + " with module address " + PointerToString( m_moduleHandle ) );
        }
        catch ( const std::exception& e )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CGenericPlugin:Unlink: Std Exception while invoking Unload on plugin " + 
                m_metaData->GetModuleFilename() + " with module address " + PointerToString( m_moduleHandle ) + ". what: " + CString( e.what() ) );
        }
        catch ( ... )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CGenericPlugin:Unlink: Unknown exception while invoking Unload on plugin " + 
                m_metaData->GetModuleFilename() + " with module address " + PointerToString( m_moduleHandle ) );
        }

        // Cleanup recources
        memset( m_funcPointers, 0, sizeof( m_funcPointers ) );
        m_moduleHandle = GUCEF_NULL;
        m_metaData.Unlink();
    }

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGenericPlugin::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_moduleHandle;
}

/*-------------------------------------------------------------------------*/

CString
CGenericPlugin::GetDescription( void ) const
{GUCEF_TRACE;

    if ( IsLoaded() )
    {
        return reinterpret_cast< TGUCEFGENERICPLUGFPTR_GetDescription >( m_funcPointers[ GPLUGINFUNCPTR_DESCRIPTION ] )();
    }

    return CString();
}

/*-------------------------------------------------------------------------*/

CString
CGenericPlugin::GetCopyright( void ) const
{GUCEF_TRACE;

    if ( IsLoaded() )
    {
        return reinterpret_cast< TGUCEFGENERICPLUGFPTR_GetCopyright >( m_funcPointers[ GPLUGINFUNCPTR_COPYRIGHT ] )();
    }

    return CString();
}

/*-------------------------------------------------------------------------*/

TVersion
CGenericPlugin::GetVersion( void ) const
{GUCEF_TRACE;

    if ( IsLoaded() )
    {
        TVersion versionInfo;
        reinterpret_cast< TGUCEFGENERICPLUGFPTR_GetVersion >( m_funcPointers[ GPLUGINFUNCPTR_VERSION ] )( &versionInfo );

        return versionInfo;
    }

    TVersion unknownVersion = { -1, -1, -1, -1 };
    return unknownVersion;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
