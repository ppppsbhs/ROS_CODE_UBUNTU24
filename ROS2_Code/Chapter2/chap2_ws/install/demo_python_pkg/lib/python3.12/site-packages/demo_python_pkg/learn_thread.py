import threading
import requests

class Download:
    def download(self, url, callback_world_count):
        print(f'line: {threading.get_ident()} downloading:{url}')
        response = requests.get(url)
        response.encoding = 'urf-8'
        callback_world_count(url,response.text)

    def start_download(self, url, callback_world_count):
        # 创建线程
        thread = threading.Thread(target=self.download, args=(url,callback_world_count))

        # 启动线程
        thread.start()
        


def world_count(url, result):
    print(f"{url}:{len(result)}->{result[:5]}")

def main():
    download = Download()
    download.start_download('http://0.0.0.0:8000/novel1.txt',world_count)
    download.start_download('http://0.0.0.0:8000/novel2.txt',world_count)
    download.start_download('http://0.0.0.0:8000/novel3.txt',world_count)