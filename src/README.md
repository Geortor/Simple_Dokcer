## Part 1. Готовый докер

##### Взял официальный докер-образ с **nginx** и выкачал его при помощи `docker pull`.

![Alt text](images/docker_pull.png)

##### Проверил наличие докер-образа через `docker images`.

![Alt text](images/docker_images.png)

##### Запустил докер-образ через `docker run -d [image_id|repository]`.

![Alt text](images/docker_run.png)

##### Проверил, что образ запустился через `docker ps`.

![Alt text](images/docker_ps.png)

##### Посмотрел информацию о контейнере через `docker inspect [container_id|container_name]`.

![Alt text](images/docker_inspect.png)
![Alt text](images/docker_inspect_ports.png)
![Alt text](images/docker_inspect_ip.png)
![Alt text](images/docker_inspect_size.png)

##### Остановил докер контейнер через `docker stop [container_id|container_name]`.

![Alt text](images/docker_stop.png)

##### Проверил, что контейнер остановился через `docker ps`.

![Alt text](images/docker_ps2.png)

##### Запустил докер с портами 80 и 443 в контейнере, замапленными на такие же порты на локальной машине, через команду *run*.

![Alt text](images/docker_run_ports.png)

##### Проверил, что в браузере по адресу *localhost:80* доступна стартовая страница **nginx**.

![Alt text](images/check_brauser.png)

##### Перезапустил докер контейнер через `docker restart [container_id|container_name]`.

![Alt text](images/docker_restart.png)

##### Проверил любым способом, что контейнер запустился.

![Alt text](images/docker_ps3.png)

## Part 2. Операции с контейнером

Докер-образ и контейнер готовы. Теперь можно покопаться в конфигурации **nginx** и отобразить статус страницы.

**== Задание ==**

##### Прочитал конфигурационный файл *nginx.conf* внутри докер контейнера через команду *exec*.

![Alt text](images/cat_nginx-conf1.png)

![Alt text](images/cat_nginx-conf2.png)

##### Создал на локальной машине файл *nginx.conf*.

![Alt text](images/create_nginx.png)

##### Настроил в нем по пути */status* отдачу страницы статуса сервера **nginx**.

![Alt text](images/reload_nginx.png)

##### Скопировал созданный файл *nginx.conf* внутрь докер-образа через команду `docker cp`.

![Alt text](images/docker_cp.png)

##### Перезапустил **nginx** внутри докер-образа через команду *exec*.

![Alt text](images/docker_nginx_reload.png)

##### Проверил, что по адресу *localhost:80/status* отдается страничка со статусом сервера **nginx**.

![Alt text](images/check_brauser2.png)

##### Экспортировал контейнер в файл *container.tar* через команду *export*.

![Alt text](images/docker_export.png)

##### Остановил контейнер.

![Alt text](images/docker_stop2.png)

##### Удалил образ через `docker rmi [image_id|repository]`, не удаляя перед этим контейнеры.

![Alt text](images/docker_deleted.png)

##### Удалил остановленный контейнер.

![Alt text](images/docker_del_cotainer.png)

##### Импортировал контейнер обратно через команду *import*.

![Alt text](images/docker_import.png)

     - поскольку базовое использваоние import не импортирует контекст образа (требуются инструкции CMD ENTROPOINT) нам следует добавить их самостоятельно

##### Запустил импортированный контейнер.

![Alt text](images/docker_start_2.png)

##### Проверил, что по адресу *localhost:80/status* отдается страничка со статусом сервера **nginx**.

![Alt text](images/docker_start_after_import.png)

## Part 3. Мини веб-сервер

##### Написал мини-сервер на **C** и **FastCgi**, который будет возвращать простейшую страничку с надписью `Hello World!`.

![Alt text](images/hello_c.png)

##### Запустил написанный мини-сервер через *spawn-fcgi* на порту 8080.

![Alt text](images/spawn.png)

##### Написал свой *nginx.conf*, который будет проксировать все запросы с 81 порта на *127.0.0.1:8080*.

![Alt text](images/nginx_conf.png)

##### Проверил что в браузере по *localhost:81* отдается написанная тобой страничка.

![Alt text](images/hello_world_80_check.png)

##### Положил файл *nginx.conf* по пути *./nginx/nginx.conf*

![Alt text](images/conf_move.png)

## Part 4. Свой докер

#### Написал свой докер-образ, который:
##### 1) собирает исходники мини сервера на FastCgi;
##### 2) запускает его на 8080 порту;
##### 3) копирует внутрь образа написанный *./nginx/nginx.conf*;
##### 4) запускает **nginx**.

![alt text](images/dockerfile.png)
![alt text](images/bash.png)

##### Соберал написанный докер-образ через `docker build` при этом указав имя и тег.

![alt text](images/docker_build.png)

##### Проверил через `docker images`, что все собралось корректно.

![alt text](images/docker_images2.png)

##### Запустил собранный докер-образ с маппингом 81 порта на 80 на локальной машине и маппингом папки *./nginx* внутрь контейнера по адресу, где лежат конфигурационные файлы **nginx**'а.

![alt text](images/docker_run_svoi.png)

##### Проверил, что по localhost:80 доступна страничка написанного мини сервера.

![alt text](images/curl_svoi_docker.png)

##### Дописал в *./nginx/nginx.conf* проксирование странички */status*, по которой надо отдавать статус сервера **nginx**.

![alt text](images/docker_status2.png)

##### Перезапустил докер-образ.

![alt text](images/cont_restrat.png)

##### Проверил, что теперь по *localhost:80/status* отдается страничка со статусом **nginx**

![alt text](images/status.png)


## Part 5. **Dockle**

После написания образа никогда не будет лишним проверить его на безопасность.

**== Задание ==**

##### Просканировал образ из предыдущего задания через `dockle [image_id|repository]`.

![alt text](images/dockle.png)


##### Исправил образ так, чтобы при проверке через **dockle** не было ошибок и предупреждений.

- Вывод dockle

![alt text](images/dockle_change.png)

- Исправления 

![Alt text](images/dockle_change2.png)

## Part 6. Базовый **Docker Compose**

##### Написал файл *docker-compose.yml*, с помощью которого:
- 1) Поднял докер-контейнер из [Части 5].
- 2) Поднял докер-контейнер с **nginx**, который будет проксировать все запросы с 8080 порта на 81 порт первого контейнера.
- Замапbk 8080 порт второго контейнера на 80 порт локальной машины.

![alt text](images/docker_compose.png)

##### Остановил все запущенные контейнеры.

![alt text](images/docker_ps_stop.png)

##### Соберал и запусти проект с помощью команд `docker-compose build` и `docker-compose up`.

- build
![alt text](images/docker_compose_build.png)

- up
![alt text](images/compose_up.png)

##### Проверил, что в браузере по *localhost:80* отдается написанная тобой страничка, как и ранее.

![alt text](images/docker_compose_up.png)
