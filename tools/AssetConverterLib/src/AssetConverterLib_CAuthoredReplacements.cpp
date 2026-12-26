/*
 *  AssetConverterLib: the authored replacements of parts of an asset in the intermediate of a pack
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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CAuthoredReplacements.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAuthoredReplacements::FolderSuffix = ".replace";
const CORE::CString CAuthoredReplacements::MeshSuffix = ".glb";
const CORE::CString CAuthoredReplacements::MaterialParamsSuffix = ".material-params.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ReplacementSource = "AuthoredReplacements";

/** The file names of the replace folder of an asset, sorted */
void
ListReplacements( const CORE::CString& folder, CORE::CString::StringSet& names )
{
    names.clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( folder.IsNULLOrEmpty() || !vfs.DirExists( folder ) )
        return;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, false, true, CORE::CString::Empty, GUCEF_UINT32MAX );
    for ( size_t f=0; f<files.size(); ++f )
        names.insert( CVfsPaths::NameOf( files[ f ] ) );
}

CORE::CString
GetReplaceFolder( const CORE::CString& intermediateDir, const CORE::CString& assetPath )
{
    if ( intermediateDir.IsNULLOrEmpty() || assetPath.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    return CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) ) + CAuthoredReplacements::FolderSuffix;
}

/** The name of a baked file without the content hash the baker puts before its extension */
CORE::CString
WithoutContentHash( const CORE::CString& stem )
{
    const CORE::CString::StringVector parts = stem.ParseElements( '.', true );
    if ( parts.size() < 2 )
        return stem;
    const CORE::CString& last = parts[ parts.size()-1 ];
    if ( 16 != last.Length() )
        return stem;
    for ( UInt32 i=0; i<16; ++i )
    {
        const char c = last.C_String()[ i ];
        if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) ) )
            return stem;
    }
    return stem.CutChars( last.Length() + 1, false );
}

bool
IsOfTexture( const CORE::CString& replacementStem, const CAssetTexture& texture )
{
    const CORE::CString wanted = WithoutContentHash( replacementStem );
    if ( !texture.m_name.IsNULLOrEmpty() && ( texture.m_name.Equals( replacementStem, false ) || texture.m_name.Equals( wanted, false ) ) )
        return true;
    if ( texture.m_sources.empty() )
        return false;
    const CORE::CString source = CVfsPaths::StemOf( texture.m_sources[ 0 ] );
    return source.Equals( replacementStem, false ) || source.Equals( wanted, false ) || WithoutContentHash( source ).Equals( wanted, false );
}

bool
HasMember( const CORE::CDataNode& node, const char* name )
{
    return GUCEF_NULL != node.GetAttribute( name ) || GUCEF_NULL != node.FindChild( name );
}

void
ApplyMembers( const CORE::CDataNode& params, CAssetMaterial& material )
{
    CAssetMaterial values;
    values.Deserialize( params );
    if ( HasMember( params, "baseColorFactor" ) )
        for ( UInt32 i=0; i<4; ++i )
            material.m_baseColorFactor[ i ] = values.m_baseColorFactor[ i ];
    if ( HasMember( params, "metallicFactor" ) )
        material.m_metallicFactor = values.m_metallicFactor;
    if ( HasMember( params, "roughnessFactor" ) )
        material.m_roughnessFactor = values.m_roughnessFactor;
    if ( HasMember( params, "emissiveFactor" ) )
        for ( UInt32 i=0; i<3; ++i )
            material.m_emissiveFactor[ i ] = values.m_emissiveFactor[ i ];
    if ( HasMember( params, "emissiveStrength" ) )
        material.m_emissiveStrength = values.m_emissiveStrength;
    if ( HasMember( params, "alphaMode" ) )
        material.m_alphaMode = values.m_alphaMode;
    if ( HasMember( params, "alphaCutoff" ) )
        material.m_alphaCutoff = values.m_alphaCutoff;
    if ( HasMember( params, "doubleSided" ) )
        material.m_doubleSided = values.m_doubleSided;
    if ( HasMember( params, "unlit" ) )
        material.m_unlit = values.m_unlit;
}

void
ApplyMaterialParams( CAssetScene& scene, const CORE::CString& path, CConversionReport& report )
{
    CORE::CDataNode document;
    if ( !CCanonicalJson::Load( path, document ) )
    {
        report.AddError( ReplacementSource, path, "the material parameters are not a JSON document" );
        return;
    }
    const CORE::CDataNode* materials = document.FindChild( "materials" );
    if ( GUCEF_NULL == materials )
    {
        report.AddError( ReplacementSource, path, "the material parameters have no array \"materials\"" );
        return;
    }
    CORE::CDataNode::const_iterator m = materials->ConstBegin();
    while ( m != materials->ConstEnd() )
    {
        const CORE::CDataNode& params = *(*m);
        ++m;
        const CORE::CString name = params.GetAttributeValueOrChildValueByName( "name" ).AsString();
        const bool all = name.IsNULLOrEmpty() || "*" == name;
        UInt32 changed = 0;
        for ( size_t i=0; i<scene.m_materials.size(); ++i )
        {
            if ( !all && scene.m_materials[ i ].m_name != name )
                continue;
            ApplyMembers( params, scene.m_materials[ i ] );
            ++changed;
        }
        if ( 0 == changed )
            report.AddWarning( ReplacementSource, path, all ? CORE::CString( "the asset has no material" ) : "the asset has no material " + name );
        else
            report.AddInfo( ReplacementSource, all ? CORE::CString( "*" ) : name, CORE::UInt32ToString( changed ) + " material(s) take the authored parameters" );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAuthoredReplacements::FindMesh( const CORE::CString& intermediateDir, const CORE::CString& assetPath, CORE::CString& vfsPath, CORE::CString& problem )
{GUCEF_TRACE;

    vfsPath.Clear();
    problem.Clear();
    const CORE::CString folder = GetReplaceFolder( intermediateDir, assetPath );
    CORE::CString::StringSet names;
    ListReplacements( folder, names );
    const CORE::CString stem = CVfsPaths::StemOf( assetPath );
    CORE::CString only;
    UInt32 meshes = 0;
    for ( CORE::CString::StringSet::const_iterator n=names.begin(); n!=names.end(); ++n )
    {
        if ( !CVfsPaths::ExtensionOf( (*n) ).Equals( "glb", false ) )
            continue;
        if ( CVfsPaths::StemOf( (*n) ).Equals( stem, false ) )
        {
            vfsPath = CVfsPaths::Join( folder, (*n) );
            return true;
        }
        only = (*n);
        ++meshes;
    }
    if ( 0 == meshes )
        return false;
    if ( meshes > 1 )
    {
        problem = folder + " holds " + CORE::UInt32ToString( meshes ) + " replacement meshes and none is named " + stem + MeshSuffix;
        return false;
    }
    vfsPath = CVfsPaths::Join( folder, only );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAuthoredReplacements::Apply( CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CConversionReport& report )
{GUCEF_TRACE;

    if ( intermediateDir.IsNULLOrEmpty() || assetPath.IsNULLOrEmpty() )
        return;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString params = CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) ) + MaterialParamsSuffix;
    if ( vfs.FileExists( params ) )
    {
        scene.AddDependency( params );
        ApplyMaterialParams( scene, params, report );
    }

    const CORE::CString folder = GetReplaceFolder( intermediateDir, assetPath );
    CORE::CString::StringSet names;
    ListReplacements( folder, names );
    for ( CORE::CString::StringSet::const_iterator n=names.begin(); n!=names.end(); ++n )
    {
        const CORE::CString extension = CVfsPaths::ExtensionOf( (*n) ).Lowercase();
        if ( "png" != extension && "ktx2" != extension )
            continue;
        const CORE::CString path = CVfsPaths::Join( folder, (*n) );
        scene.AddDependency( path );
        const CORE::CString stem = CVfsPaths::StemOf( (*n) );
        UInt32 replaced = 0;
        for ( size_t t=0; t<scene.m_textures.size(); ++t )
        {
            CAssetTexture& texture = scene.m_textures[ t ];
            if ( !IsOfTexture( stem, texture ) )
                continue;
            texture.m_sources.clear();
            texture.m_sources.push_back( path );
            texture.m_operations.clear();
            texture.m_missing = false;
            ++replaced;
        }
        if ( 0 == replaced )
            report.AddWarning( ReplacementSource, path, "no texture of the asset has the name " + stem + ": the replacement is not used" );
        else
            report.AddInfo( ReplacementSource, stem, "the texture is replaced by " + CVfsPaths::NameOf( path ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
