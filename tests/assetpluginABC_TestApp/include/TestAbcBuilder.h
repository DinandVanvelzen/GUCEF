/*
 *  assetpluginABC_TestApp: builder of synthetic Alembic archives of the Ogawa layout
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

#ifndef GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCBUILDER_H
#define GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCPROPERTY_H
#include "TestAbcProperty.h"
#define GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCPROPERTY_H
#endif /* GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCPROPERTY_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCMESHSPEC_H
#include "TestAbcMeshSpec.h"
#define GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCMESHSPEC_H
#endif /* GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCMESHSPEC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Builds an Alembic archive in the Ogawa layout: the objects with their properties, the time samplings, and writes the
 *  layout as the Alembic library does (groups and data, the headers of properties and objects, the indexed meta data), with
 *  the damages that tests need. Object 0 is the top object of the archive.
 */
class CTestAbcBuilder
{
    public:

    enum EDamage
    {
        DAMAGE_NONE = 0,
        DAMAGE_NOT_FROZEN,          /**< the writer did not finish: the frozen flag of the header is not set */
        DAMAGE_SIGNATURE,           /**< no Ogawa signature */
        DAMAGE_HDF5,                /**< the signature of an HDF5 file, the container of Alembic before 1.5 */
        DAMAGE_TRUNCATED,           /**< half of the file */
        DAMAGE_TOO_SHORT,           /**< eight bytes */
        DAMAGE_ROOT_OUTSIDE,        /**< the root group lies past the end of the file */
        DAMAGE_ROOT_TOO_SMALL,      /**< the root group has two children */
        DAMAGE_SHARED_GROUP,        /**< the second child of the top object has the group of the first */
        DAMAGE_HEADERS_CUT          /**< the headers of the child objects of the top object end inside a name */
    };

    CTestAbcBuilder( void );

    /** The version of the library that wrote the archive; 10709 is 1.7.9 */
    void SetLibraryVersion( GUCEF::UInt32 version );

    void SetFileVersion( GUCEF::UInt32 version );

    void SetArchiveMetaData( const GUCEF::CORE::CString& metaData );

    /** Writes every meta data of a property and an object in its header instead of in the indexed table */
    void SetInlineMetaData( bool inlineMetaData );

    /** A sampling that starts at 'startTime' and has a sample every 'timePerCycle' seconds; the index of the sampling */
    GUCEF::UInt32 AddUniformTimeSampling( GUCEF::Float64 timePerCycle, GUCEF::Float64 startTime );

    /** A sampling with the given sample times; the index of the sampling */
    GUCEF::UInt32 AddAcyclicTimeSampling( const GUCEF::vector< GUCEF::Float64 >& times );

    /** An object below the parent (0, the top object, for none): its name and the meta data of its schema; the index */
    GUCEF::UInt32 AddObject( const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& metaData, GUCEF::UInt32 parent = 0 );

    /** The compound that holds the properties of an object */
    CTestAbcProperty& GetProperties( GUCEF::UInt32 object );

    /**
     *  A transform: 'operations' are the encoded operations ((type << 4) | hint: 0 scale, 1 translate, 2 rotate, 3 matrix, 4 to 6
     *  rotate about X, Y and Z), 'samples' the values of the operations of every sample
     */
    GUCEF::UInt32 AddXform( const GUCEF::CORE::CString& name, GUCEF::UInt32 parent, const GUCEF::vector< GUCEF::UInt8 >& operations, const GUCEF::vector< GUCEF::vector< GUCEF::Float64 > >& samples, GUCEF::UInt32 timeSampling = 0, bool inherits = true );

    /** A transform with one translation */
    GUCEF::UInt32 AddTranslation( const GUCEF::CORE::CString& name, GUCEF::UInt32 parent, GUCEF::Float64 x, GUCEF::Float64 y, GUCEF::Float64 z );

    GUCEF::UInt32 AddMesh( const GUCEF::CORE::CString& name, GUCEF::UInt32 parent, const CTestAbcMeshSpec& spec, bool subdivision = false );

    /** A face set below a shape; the faces are those of the first sample */
    GUCEF::UInt32 AddFaceSet( const GUCEF::CORE::CString& name, GUCEF::UInt32 shape, const GUCEF::vector< GUCEF::Float64 >& faces );

    /** A camera: the sixteen core values of every sample */
    GUCEF::UInt32 AddCamera( const GUCEF::CORE::CString& name, GUCEF::UInt32 parent, const GUCEF::vector< GUCEF::vector< GUCEF::Float64 > >& samples, GUCEF::UInt32 timeSampling = 0 );

    GUCEF::UInt32 AddPoints( const GUCEF::CORE::CString& name, GUCEF::UInt32 parent, const GUCEF::vector< GUCEF::Float64 >& positions );

    GUCEF::UInt32 AddCurves( const GUCEF::CORE::CString& name, GUCEF::UInt32 parent, const GUCEF::vector< GUCEF::Float64 >& positions, const GUCEF::vector< GUCEF::Float64 >& pointCounts, GUCEF::UInt32 type, GUCEF::UInt32 periodicity, GUCEF::UInt32 basis );

    /** The visibility of an object: one value per sample, -1 deferred, 0 hidden, 1 visible */
    void SetVisibility( GUCEF::UInt32 object, const GUCEF::vector< GUCEF::Float64 >& samples, GUCEF::UInt32 timeSampling = 0 );

    /** The bytes of the file */
    void Build( GUCEF::vector< GUCEF::UInt8 >& bytes, EDamage damage = DAMAGE_NONE );

    /** Writes the file below the work folder */
    bool BuildToFile( const GUCEF::CORE::CString& relativePath, EDamage damage = DAMAGE_NONE );

    private:

    class CObject
    {
        public:

        GUCEF::CORE::CString name;
        GUCEF::CORE::CString metaData;
        GUCEF::UInt32 parent;
        GUCEF::vector< GUCEF::UInt32 > children;
        CTestAbcProperty properties;

        CObject( void );
    };

    class CTimeSampling
    {
        public:

        GUCEF::Float64 timePerCycle;
        GUCEF::vector< GUCEF::Float64 > times;
        GUCEF::UInt32 maxSamples;

        CTimeSampling( void );
    };

    CTestAbcBuilder( const CTestAbcBuilder& src );
    CTestAbcBuilder& operator=( const CTestAbcBuilder& src );

    GUCEF::UInt64 AppendData( const GUCEF::vector< GUCEF::UInt8 >& bytes );
    GUCEF::UInt64 AppendGroup( const GUCEF::vector< GUCEF::UInt64 >& children );
    GUCEF::UInt32 GetMetaIndex( const GUCEF::CORE::CString& metaData );
    void AppendHeader( GUCEF::vector< GUCEF::UInt8 >& out, const CTestAbcProperty& property );
    GUCEF::UInt64 WriteProperty( const CTestAbcProperty& property );
    GUCEF::UInt64 WriteObject( GUCEF::UInt32 object, EDamage damage );
    CTestAbcProperty MakeParam( const CTestAbcParamSpec& spec, GUCEF::UInt32 timeSampling ) const;
    void MakeGeometry( CTestAbcProperty& geom, const CTestAbcMeshSpec& spec ) const;

    GUCEF::vector< CObject > m_objects;
    GUCEF::vector< CTimeSampling > m_timeSamplings;
    GUCEF::vector< GUCEF::CORE::CString > m_indexedMetaData;
    GUCEF::vector< GUCEF::UInt8 > m_out;
    GUCEF::UInt32 m_libraryVersion;
    GUCEF::UInt32 m_fileVersion;
    GUCEF::CORE::CString m_archiveMetaData;
    bool m_inlineMetaData;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCBUILDER_H ? */
