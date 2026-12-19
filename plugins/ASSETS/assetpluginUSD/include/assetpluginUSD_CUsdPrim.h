/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H
#include "assetpluginUSD_CUsdPrimIndex.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H
#include "assetpluginUSD_CUsdValue.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

class CUsdStage;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A prim of a stage with the opinions of all its places composed: a view that is valid as long as the stage is open.
 *  Values are resolved when they are asked for: the strongest opinion wins, list operations are applied weakest first,
 *  the paths that opinions name are moved to the namespace of the stage and the times of time samples to the time of the stage.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdPrim
{
    public:

    CUsdPrim( void );

    CUsdPrim( const CUsdStage& stage, const CUsdPrimIndex& index );

    bool IsValid( void ) const;

    const CUsdStage& GetStage( void ) const;

    const CUsdPrimIndex& GetIndex( void ) const;

    const CUsdPath& GetPath( void ) const;

    /** The path of the prim this one is a copy of: the prototype prim for an instance and what is below it, else the path of the prim itself */
    const CUsdPath& GetSourcePath( void ) const;

    CORE::CString GetName( void ) const;

    /** The type name such as "Mesh" or "Xform"; empty for a prim without a type */
    CORE::CString GetTypeName( void ) const;

    /** True when a def opinion exists: the prim is more than an over */
    bool IsDefined( void ) const;

    /** True for a class prim: it serves arcs and is not part of the scene */
    bool IsAbstract( void ) const;

    /** False for a prim that is deactivated: it and what is below it are not part of the scene */
    bool IsActive( void ) const;

    bool IsInstance( void ) const;

    bool IsInstanceProxy( void ) const;

    /** The strongest value of a metadata field of the prim (not a list operation: see GetApiSchemas()) */
    bool GetMetadata( const CORE::CString& field, CUsdValue& out ) const;

    /** The applied API schemas such as "MaterialBindingAPI" and "SkelBindingAPI" */
    void GetApiSchemas( CORE::CString::StringVector& schemas ) const;

    bool HasApiSchema( const CORE::CString& schema ) const;

    void GetChildNames( CORE::CString::StringVector& names ) const;

    bool GetChild( const CORE::CString& name, CUsdPrim& out ) const;

    /** False for the prims at the top of the stage */
    bool GetParent( CUsdPrim& out ) const;

    /** The names of the properties (attributes and relationships) in the order of the opinions, strongest first */
    void GetPropertyNames( CORE::CString::StringVector& names ) const;

    bool HasProperty( const CORE::CString& name ) const;

    /** The value of an attribute without time: the strongest default value, or else the first time sample of the strongest samples; false for no value and for a blocked value */
    bool GetAttribute( const CORE::CString& name, CUsdValue& out ) const;

    /** As GetAttribute(), and the identifier of the layer that holds the value, which asset paths in the value are relative to */
    bool GetAttributeWithLayer( const CORE::CString& name, CUsdValue& out, CORE::CString& layerIdentifier ) const;

    /** The time samples of an attribute, from the strongest opinion that has samples, with the times in the time of the stage */
    bool GetTimeSamples( const CORE::CString& name, CUsdValue& samples ) const;

    /** A metadata field of a property such as "interpolation", "elementSize", "typeName" or "variability" */
    bool GetPropertyMetadata( const CORE::CString& name, const CORE::CString& field, CUsdValue& out ) const;

    /** The targets of a relationship as paths in the stage */
    void GetRelationshipTargets( const CORE::CString& name, CORE::CString::StringVector& targets ) const;

    /** The attributes an attribute connects to, as paths in the stage */
    void GetConnections( const CORE::CString& name, CORE::CString::StringVector& targets ) const;

    private:

    /** The paths of a list operation field of a property, weakest first, moved into the stage */
    void ComposePaths( const CORE::CString& property, const char* field, CORE::CString::StringVector& paths ) const;

    const CUsdStage* m_stage;
    const CUsdPrimIndex* m_index;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H ? */
