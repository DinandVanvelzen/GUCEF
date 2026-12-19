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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgrePrerequisites.h>

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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
 *  A buffer of float4 values that shaders read, with a copy in memory: ranges of it are handed out, written and given back.
 *  Writing a range changes the copy and marks the range; Upload() sends what is marked in one piece. The buffer grows by doubling
 *  up to what the render system takes.
 *
 *  Offset 0 is a range that is always there and never handed out: it has the values that a shader reads when an object has
 *  no range of its own.
 *
 *  Not thread safe: it belongs to the thread that renders.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextVectorBuffer
{
    public:

    /** 'defaultSize' float4 values at offset 0 are the defaults, zero until SetDefaults() */
    COgreNextVectorBuffer( UInt32 defaultSize, UInt32 initialCapacity );

    ~COgreNextVectorBuffer();

    /** Makes the buffer of the render system on the first Upload(); without this only the copy is there */
    void SetVaoManager( Ogre::VaoManager* vaoManager );

    /** Writes the values at offset 0; 'values' has 4 floats for each of the 'defaultSize' values */
    void SetDefaults( const Float32* values );

    /** A range of 'size' float4 values that are zero. Returns its offset in float4 values, 0 when the buffer cannot grow that far */
    UInt32 Allocate( UInt32 size );

    /** Gives a range back that Allocate() returned, with the size it was asked for */
    void Free( UInt32 offset, UInt32 size );

    /** Writes 'size' float4 values from 'offset' */
    bool Write( UInt32 offset, const Float32* values, UInt32 size );

    /** The copy of the values from 'offset', NULL behind the end. Valid until the next Allocate() */
    const Float32* GetValues( UInt32 offset ) const;

    /** Sends the changes to the render system. Not between the start and the end of a render pass. Allocates nothing without a change */
    void Upload( void );

    bool HasChanges( void ) const;

    /** The buffer to bind, NULL before the first Upload() */
    Ogre::ReadOnlyBufferPacked* GetBuffer( void ) const;

    /** The number of float4 values that the copy has room for */
    UInt32 GetCapacity( void ) const;

    /** The number of float4 values that are handed out, without the defaults */
    UInt32 GetUsedSize( void ) const;

    private:

    typedef GUCEF::vector< Float32 >                    TFloatVector;
    typedef GUCEF::vector< UInt32 >                     TOffsetVector;
    typedef GUCEF::map< UInt32, TOffsetVector >         TFreeRangeMap;    /**< the free ranges by their size */

    void MarkChanged( UInt32 offset, UInt32 size );
    void DestroyBuffer( void );

    COgreNextVectorBuffer( const COgreNextVectorBuffer& src );              /**< not implemented */
    COgreNextVectorBuffer& operator=( const COgreNextVectorBuffer& src );   /**< not implemented */

    private:

    Ogre::VaoManager* m_vaoManager;
    Ogre::ReadOnlyBufferPacked* m_buffer;
    UInt32 m_defaultSize;
    UInt32 m_end;               /**< the first offset that was never handed out */
    UInt32 m_usedSize;
    UInt32 m_changedStart;
    UInt32 m_changedEnd;        /**< equal to the start when nothing is changed */
    TFloatVector m_values;
    TFreeRangeMap m_freeRanges;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H ? */
