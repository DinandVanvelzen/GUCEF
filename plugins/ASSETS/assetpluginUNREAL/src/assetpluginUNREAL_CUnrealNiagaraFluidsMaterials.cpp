/*
 *  assetpluginUNREAL: The NiagaraFluids volume materials a gas is drawn with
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAFLUIDSMATERIALS_H
#include "assetpluginUNREAL_CUnrealNiagaraFluidsMaterials.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAFLUIDSMATERIALS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAFLUIDSMATERIALS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/
namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const*
CUnrealNiagaraFluidsMaterials::GetKnownMaterials( void )
{GUCEF_TRACE;

    static const char* const names[] = { "MI_RayMarch_Fire_Ramps", GUCEF_NULL };
    return names;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraFluidsMaterials::Apply( const CORE::CString& material, ASSETCONVERTER::CAssetGasSimulation& gas )
{GUCEF_TRACE;

    const Int32 dot = material.HasChar( '.', false );
    const Int32 slash = material.HasChar( '/', false );
    CORE::CString name = material;
    if ( dot >= 0 )
        name = material.SubstrFromRange( (UInt32) dot + 1, material.Length() );
    else
    if ( slash >= 0 )
        name = material.SubstrFromRange( (UInt32) slash + 1, material.Length() );
    if ( !name.Equals( "MI_RayMarch_Fire_Ramps", false ) )
        return false;

    typedef ASSETCONVERTER::CAssetGasSimulation::SRampKey TKey;
    gas.temperatureRamp.clear();
    gas.temperatureRamp.push_back( TKey( 0.0f, 0.0f, 0.0f, 0.0f ) );
    gas.temperatureRamp.push_back( TKey( 0.25f, 0.5f, 0.05f, 0.0f ) );
    gas.temperatureRamp.push_back( TKey( 0.5f, 1.0f, 0.35f, 0.05f ) );
    gas.temperatureRamp.push_back( TKey( 0.8f, 1.0f, 0.75f, 0.3f ) );
    gas.temperatureRamp.push_back( TKey( 1.0f, 1.0f, 1.0f, 0.85f ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/
}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
