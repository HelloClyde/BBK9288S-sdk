#ifndef		_FSYSTEM_H_
#define		_FSYSTEM_H_

#define		FS_FILE			FAT_FILE
#define		FS_O_RDONLY		"rb"
#define		FS_O_WRONLY		"wb"

#define		DA_READONLY     0x01    // Read only
#define		DA_HIDDEN       0x02    // Hidden
#define		DA_SYSTEM       0x04    // System
#define		DA_VOLUME       0x08    // Volume label
#define		DA_DIR          0x10    // Subdirectory
#define		DA_ARCHIVE      0x20    // Needs archiving
#define		DA_VFAT         0x0F    // Illegal combination == vFAT

/* F_LSEEK */
#ifndef		SEEK_SET
#define		SEEK_SET		0
#define		SEEK_CUR		1
#define		SEEK_END		2
#endif

#ifndef		EOF
#define		EOF				(-1)
#endif

#ifndef		_SIZE_T
#define		_SIZE_T
typedef unsigned int size_t;
#endif

#define		MAX_PATH		260

// structures

struct diskfree_t
{
	unsigned	total_clusters; 		/* Total cluster number 	 */
	unsigned	avail_clusters; 		/* Available cluster number  */
	unsigned	sectors_per_cluster;	/* Sector number per cluster */
	unsigned	bytes_per_sector;		/* Byte number per sector	 */
};

struct _stat 
{
	unsigned short		st_dev;		// 磁碟機代碼或包含此檔案的設備代碼
	unsigned short		st_mode;	// 檔案模式的位元遮罩
	unsigned short		st_rdev;	// 與 st_dev 同
	unsigned long		st_size;	// 檔案大小 (byte)
	unsigned long		st_atime;	// 最近一次被修改的時間
	unsigned long		st_mtime;	// 與 st_atime 同
	unsigned long		st_ctime;	// creation time
};

struct u_FAT_directory
{
	unsigned char		name[8];
	unsigned char		ext[3];
	unsigned char		attribute;
	unsigned char		reserved[10];	// chilong: reserved[0] stores the file access right
	unsigned short		time;
	unsigned short		date;
	unsigned short		startCluster;
	unsigned long		fsize;
};

typedef struct u_FAT_FILE
{
	short                   deviceID;			// device ID
	struct u_FAT_directory	dirEntry;			// 32 byte 的 directory 結構
	unsigned short*			buffer;				// 每個檔案的 buffer (可作為 cache
	unsigned long			rootSec;			// The file is in which root sector
	unsigned short			nThDirEntry;		// Is nth entry in its root dir sector, count from 0
	unsigned short			subDirClusNo;		// 檔案的 Dir Entry 所屬的子目錄在那一個 cluster
												// 0, 表示此 Dir Entry在根目錄
	unsigned short			nthInsubDirClusNo;	// this is the Nth entry in the sub-dir cluster
	unsigned short			lastCluster;		// Last Cluster for later updating; if it is 0, 
												// the cluster should be searched before accessing;
												// otherwise, it is the one pointed by file position
	int                     fhandle;			// File Handle
	long                    fpos;				// Absolute file position in a file
	short                   drive;				// the drive number this file is located
	unsigned short          flags;				// the status flag
	int                     ownerID;			// the ID of the thread that opens this file

	unsigned short*			pClusterList;
	unsigned long			nCurrentCluster;
	int						bIsBufferEmpty;
} FAT_FILE;

struct ffblk
{
	long			ff_reserved;		// pointer to ffInternal		
	long			ff_fsize;			// file size
	unsigned long	ff_attrib;			// attribute found
	unsigned short	ff_ftime;			// file time
	unsigned short	ff_fdate;			// file date
	short			ff_drive;			// the target drive
	unsigned char	ff_name[MAX_PATH * 2];	// found file name
	int				ff_StartLump;
};

#define		fs_fopen			(*tpDL_FSTable->fopen)
#define		fs_fclose			(*tpDL_FSTable->fclose)
#define		fs_fread			(*tpDL_FSTable->fread)
#define		fs_fwrite			(*tpDL_FSTable->fwrite)
#define		fs_fseek			(*tpDL_FSTable->fseek)
#define		fs_ftell			(*tpDL_FSTable->ftell)
#define		fs_feof				(*tpDL_FSTable->feof)
#define		fs_ferror			(*tpDL_FSTable->ferror)
#define		fs_clearerr			(*tpDL_FSTable->clearerr)
#define		fs_remove			(*tpDL_FSTable->remove)
#define		fs_rename			(*tpDL_FSTable->rename)
#define		fs_chdir			(*tpDL_FSTable->chdir)
#define		fs_mkdir			(*tpDL_FSTable->mkdir)
#define		fs_rmdir			(*tpDL_FSTable->rmdir)
#define		fs_getfn			(*tpDL_FSTable->getfn)
#define		fs_findfirst		(*tpDL_FSTable->findfirst)
#define		fs_findnext			(*tpDL_FSTable->findnext)
#define		fs_findclose		(*tpDL_FSTable->findclose)
#define		fs_get_free			(*tpDL_FSTable->get_free)
#define		fs_getcwd			(*tpDL_FSTable->getcwd)
#define		fs_getcwd2			(*tpDL_FSTable->getcwd2)

#define		fs_stat				(*tpDL_FSTable->stat)

#define		fs_init				(*tpDL_FSTable->init)
#define		fs_format			(*tpDL_FSTable->format)
#define		fs_refresh_cache	(*tpDL_FSTable->refresh_cache)

#define		fs_read_cluster		(*tpDL_FSTable->read_cluster)
#define		fs_abs_read			(*tpDL_FSTable->abs_read)

#define		fs_access			(*tpDL_FSTable->access)
#define		fs_update			(*tpDL_FSTable->update)
#define		fs_flush_cache		(*tpDL_FSTable->flush_cache)

#endif		// _FSYSTEM_H_