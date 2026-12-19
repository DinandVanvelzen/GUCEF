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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreRenderable.h>

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H
#include "pluginglueOGRENEXT_COgreNextVectorBuffer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#include "pluginglueOGRENEXT_COgreNextObjectData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The records of the drawn objects that have data for the shaders of GUCEF. A renderable has the index of its record as the
 *  custom parameter ObjectDataParameter, which COgreNextHlmsPbs writes into the data of each draw. Index 0 is the record of the
 *  objects that have none.
 *
 *  Objects with different records stay in one instanced draw.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextObjectDataBuffer
{
    public:

    /** The index of the custom parameter of a renderable that has the index of its record in x */
    static const Ogre::uint32 ObjectDataParameter = 0x47554346;

    static const UInt32 DefaultCapacity = 256;  /**< records */

    COgreNextObjectDataBuffer( void );

    ~COgreNextObjectDataBuffer();

    /** The index of a new record, 0 when the buffer is full: the object then has the values of the record 0 */
    UInt32 Create( const COgreNextObjectData& data );

    bool Update( UInt32 index, const COgreNextObjectData& data );

    /** Gives the record back. No renderable may have the index any more */
    void Release( UInt32 index );

    bool Get( UInt32 index, COgreNextObjectData& data ) const;

    /** The number of records without the record 0 */
    UInt32 GetCount( void ) const;

    /** Tells the renderable which record is its own; 0 takes the parameter away */
    static void Assign( Ogre::Renderable& renderable, UInt32 index );

    static UInt32 GetIndex( const Ogre::Renderable& renderable );

    /** The buffer behind the records */
    COgreNextVectorBuffer& GetVectorBuffer( void );

    private:

    COgreNextObjectDataBuffer( const COgreNextObjectDataBuffer& src );              /**< not implemented */
    COgreNextObjectDataBuffer& operator=( const COgreNextObjectDataBuffer& src );   /**< not implemented */

    private:

    COgreNextVectorBuffer m_buffer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H ? */
