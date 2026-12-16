//
//  MP42Metadata.h
//  Subler
//
//  Created by Damiano Galassi on 06/02/09.
//  Copyright 2022 Damiano Galassi. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <MP42Foundation/MP42MetadataItem.h>

NS_ASSUME_NONNULL_BEGIN

/** One immutable data element of an iTunes freeform atom. Bytes are never coerced. */
@interface MP42FreeformValue : NSObject <NSSecureCoding, NSCopying>
@property (nonatomic, readonly, copy) NSData *data;
@property (nonatomic, readonly) uint32_t typeCode;
@property (nonatomic, readonly) uint8_t typeSetIdentifier;
@property (nonatomic, readonly) uint32_t locale;
- (instancetype)initWithData:(NSData *)data typeCode:(uint32_t)typeCode typeSetIdentifier:(uint8_t)typeSetIdentifier locale:(uint32_t)locale;
- (instancetype)initWithString:(NSString *)string;
@property (nonatomic, readonly, nullable) NSString *stringValue;
- (instancetype)init NS_UNAVAILABLE;
@end

/** One atom occurrence; repeated keys and multiple ordered data elements are supported. */
@interface MP42FreeformItem : NSObject <NSSecureCoding, NSCopying>
@property (nonatomic, readonly, copy, nullable) NSString *namespaceName;
@property (nonatomic, readonly, copy, nullable) NSString *name;
@property (nonatomic, readonly, copy) NSArray<MP42FreeformValue *> *values;
- (instancetype)initWithNamespace:(nullable NSString *)namespaceName name:(nullable NSString *)name values:(NSArray<MP42FreeformValue *> *)values;
- (instancetype)init NS_UNAVAILABLE;
@end

@interface MP42Metadata : NSObject <NSSecureCoding, NSCopying>

/**
 *  Initializes a new metadata instance by a given URL
 *
 *  @param URL An URL that identifies an xml file.
 *
 *  @return The receiver, initialized with the resource specified by URL.
 */
- (nullable instancetype)initWithURL:(NSURL *)URL;

/**
 *  Returns the complete list of available metadata.
 */
@property (nonatomic, class, readonly) NSArray<NSString *> *availableMetadata;

/**
 *  Returns the complete list of writable metadata.
 */
@property (nonatomic, class, readonly) NSArray<NSString *> *writableMetadata;

- (void)addMetadataItems:(NSArray<MP42MetadataItem *> *)items;
- (void)addMetadataItem:(MP42MetadataItem *)item;

- (void)removeMetadataItem:(MP42MetadataItem *)item;
- (void)removeMetadataItems:(NSArray<MP42MetadataItem *> *)items;

@property (nonatomic, readonly) NSArray<MP42MetadataItem *> *items;

/** Ordered unrecognized file-level ---- atoms. Known iTunes fields retain their existing API.
 Setting this snapshot supports undo; removed keys are tracked across copies and archives.
 This is not QuickTime udta, mdta, or track-scoped metadata.
 */
@property (nonatomic, copy) NSArray<MP42FreeformItem *> *freeformItems;
- (NSArray<MP42FreeformItem *> *)freeformItemsForNamespace:(NSString *)namespaceName name:(NSString *)name;
/** Removes custom freeforms and preserved unknown movie-credit members. */
- (void)removeAllFreeformMetadata;
/** Explicitly removes both original-source/format fields, including undecodable records. */
- (void)removeAllQuickTimeSourceMetadata;
/** Replaces all occurrences of this key; an empty values array removes the key. */
+ (BOOL)canStoreFreeformNamespace:(NSString *)namespaceName name:(NSString *)name NS_SWIFT_NAME(canStoreFreeform(namespace:name:));
- (void)setFreeformValues:(NSArray<MP42FreeformValue *> *)values forNamespace:(NSString *)namespaceName name:(NSString *)name;


/*!
	@abstract			Filters an array of MP42MetadataItems according to identifier.
	@param			identifier
	The identifier that must be matched for a metadata item to be copied to the output array. Items are considered a match not only when their identifiers are equal to the specified identifier, and also when their identifiers conform to the specified identifier.
	@result			An instance of NSArray containing the metadata items of the target NSArray that match the specified identifier.
 */
- (NSArray<MP42MetadataItem *> *)metadataItemsFilteredByIdentifier:(NSString *)identifier;

/*!
	@abstract			Filters an array of MP42MetadataItems according to a identifiers array.
	@param			identifiers
	The identifiers that must be matched for a metadata item to be copied to the output array. Items are considered a match not only when their identifiers are equal to the specified identifier, and also when their identifiers conform to the specified identifier.
	@result			An instance of NSArray containing the metadata items of the target NSArray that match the specified identifier.
 */
- (NSArray<MP42MetadataItem *> *)metadataItemsFilteredByIdentifiers:(NSArray<NSString *> *)identifiers;

/*!
	@abstract			Filters an array of MP42MetadataItems according a data type mask.
	@param			dataType
	The identifier that must be matched for a metadata item to be copied to the output array. Items are considered a match not only when their identifiers are equal to the specified identifier, and also when their identifiers conform to the specified identifier.
	@result			An instance of NSArray containing the metadata items of the target NSArray that match the specified identifier.
 */
- (NSArray<MP42MetadataItem *> *)metadataItemsFilteredByDataType:(MP42MetadataItemDataType)dataType;

/**
 Merges the tags of the passed MP42Metadata instance

 @param metadata the instance to merge.
 */
- (void)mergeMetadata:(MP42Metadata *)metadata overwrite:(BOOL)overwrite;

@property (nonatomic, readwrite, nullable) NSUndoManager *undo;

@end

NS_ASSUME_NONNULL_END
