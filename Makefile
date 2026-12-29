all: download upload

download:server_download.c client_download.c
	gcc server_download.c -o server_download
	gcc client_download.c -o client_download

upload:server_upload.c client_upload.c
	gcc server_upload.c -o server_upload
	gcc client_upload.c -o client_upload

clean:
	rm -f server_download client_download server_upload client_upload recv.txt server_recv.txt
