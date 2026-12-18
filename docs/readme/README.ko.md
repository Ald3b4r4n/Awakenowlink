# Awakenowlink

[Português](../../README.md) · [English](README.en.md) · [Español](README.es.md) · [简体中文](README.zh-Hans.md) · [日本語](README.ja.md) · [Deutsch](README.de.md) · **한국어**

Nintendo Switch용 《젤다의 전설 꿈꾸는 섬》(*The Legend of Zelda: Link's Awakening*)의 비공식 Android ARM64 이식판입니다. 게임은 사용자의 기기에서 직접 재컴파일되어 네이티브로 실행됩니다. APK에는 런처와 런타임이 포함되어 있습니다. 플레이하려면 본인이 소유한 게임에서 추출한 파일을 사용하세요.

Awakenowlink는 Peiikai의 [LAS Recomp](https://github.com/peiikai/LASRecomp)(현재 이름은 ReAwakening)를 기반으로 합니다. <!-- old-name-ok --> 원본 프로젝트를 확장했으며, 특히 [치트](#원본-프로젝트와-다른-점)를 강화했습니다.

[**최신 APK 다운로드**](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest)

![던전에 있는 링크와 화면의 터치 조작 버튼](../screenshots/gameplay.webp)

## 원본 프로젝트와 다른 점

재컴파일, 런타임, Android 버전의 기반은 원본 프로젝트에서 가져왔습니다. Awakenowlink는 다음을 추가합니다.

- **치트**
  - 피해를 막는 무한 하트. 원본에서는 공격을 받은 뒤 하트가 다시 채워집니다.
  - 화면 버튼이나 컨트롤러의 **ZL**로 사용하는 2단 점프와 *Moon Jump*.
  - 게임 버전 1.0.0에서 검 즉시 충전.
  - 이름이나 ID로 아이템을 검색해 인벤토리에 바로 추가.
  - 루피 수량 조절과 한 번의 탭으로 탄약 보충.
  - 플레이어, 전투, 이동, 인벤토리로 나뉜 패널과 세이브 편집 바로 가기.
- **비디오.** 추가 선명화 단계 없이 화면을 확대하는 FSR 1 EASU 옵션, FPS 옆에 표시되는 배터리 온도와 발열 상태.
- **인터페이스.** 고유한 아트와 애니메이션을 갖춘 런처, Android에 맞게 다시 디자인한 게임 내 메뉴, 조절 가능한 메뉴 불투명도.
- **파일 설정.** 버전 1.0.0의 RomFS에 없는 `build_info.txt` 복구.

## 스크린샷

| 게임 내 메뉴 | 세이브 불러오기 |
|---|---|
| ![게임 위에 표시된 메뉴 막대](../screenshots/menu.webp) | ![세이브 불러오기 화면](../screenshots/load-file.png) |
| **치트: 이동** | **치트: 인벤토리** |
| ![2단 점프, Moon Jump, 동료](../screenshots/cheats-movement.png) | ![아이템 검색 및 추가](../screenshots/cheats-inventory.png) |

## Android에 설치하기

**요구 사항:** Android 11 이상, Vulkan 1.3 드라이버가 있는 ARM64 기기, 파일을 복사하고 게임을 컴파일할 여유 공간. 런처는 게임 버전 **1.0.0**, **1.0.1**, **1.1.0**을 지원합니다.

### 1. APK 다운로드 및 설치

[GitHub의 최신 버전](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest)을 여세요. **Assets**에서 `Awakenowlink-<버전>-arm64.apk`를 다운로드한 다음 휴대전화에서 여세요. Android에서 요청하면 브라우저나 파일 관리자 등 APK를 연 앱의 설치 권한을 허용하고 확인하세요.

### 2. 게임 파일 복사

휴대전화의 **문서** 등에 **Awakenowlink**라는 폴더를 만드세요. 추출한 `exefs`와 `romfs` 폴더를 모든 내용과 함께 이 폴더에 복사하세요. 두 폴더는 같은 게임 버전의 것이어야 합니다. 런처는 이미 추출된 이 두 폴더를 사용합니다.

```text
문서/
└── Awakenowlink/
    ├── exefs/
    └── romfs/
```

### 3. 폴더 선택 및 게임 설정

1. Awakenowlink를 여세요. **시스템**(*System*) 화면이 아직 열려 있지 않으면 홈 화면에서 **게임 파일 설정**(*Set up game files*)을 탭하세요.
2. **게임 파일 폴더**(*Game files folder*)를 탭하세요.
3. `exefs`와 `romfs`가 함께 보이는 **Awakenowlink** 폴더를 열고 **이 폴더 사용**(*Use this folder*)을 탭하세요. Android에서 요청하면 접근을 허용하세요.
4. 런처로 돌아와 **게임 파일 설정**(*Set up game files*)을 탭하세요. 앱이 파일을 복사하고 확인한 뒤 기기에서 게임을 컴파일할 때까지 기다리세요. 첫 설정에는 몇 분이 걸릴 수 있습니다.
5. 완료되면 홈 화면으로 돌아가 **플레이**(*Play*)를 탭하세요. 터치 조작이나 휴대전화에 연결된 컨트롤러를 사용할 수 있습니다.

### 설정에 실패한 경우

- **폴더를 선택할 수 없는 경우.** 두 폴더가 나란히 보일 때까지 **Awakenowlink** 하위 폴더를 여세요. Android가 해당 위치를 차단하면 **Awakenowlink** 폴더를 **문서**로 옮긴 뒤 다시 선택하세요.
- **파일이 불완전한 경우.** `exefs`와 `romfs`의 내용이 같은 게임 버전의 것인지, 휴대전화로 복사가 끝났는지 확인하세요. 휴대전화의 원본 폴더를 바로잡고 **게임 파일 설정**을 다시 실행하세요.
- **버전 1.0.0에서 파일 3836개 중 3835개로 표시되는 경우.** Awakenowlink 0.2.2 이상으로 업데이트하세요. 가져온 사본에 유효한 `exefs/build_info.txt`가 남아 있으면 누락된 파일의 복구를 시도합니다. 오류가 계속되면 처음 추출한 RomFS의 `build_info.txt`를 휴대전화의 `romfs` 폴더에 복사하고 설정을 다시 진행하세요.

## 업데이트

런처는 열릴 때 새로운 안정 버전을 확인합니다. 직접 확인하려면 런처에서 **Check for updates**를 여세요. 업데이트가 있으면 Android에서 설치를 확인하세요. GitHub에서 최신 공개 APK를 다운로드해 이전 버전 위에 설치하면 세이브와 설정을 유지할 수 있습니다.

## 비디오와 치트

- **비디오.** **설정 → 비디오**에서 동적 해상도, 목표 FPS, 이중 선형 필터, FSR 1 EASU, 전체 FSR 1, SMAA 안티앨리어싱을 조절하세요.
- **치트.** 세이브를 불러온 다음 게임 내 메뉴에서 **치트**(*Cheats*)를 여세요. 무한 하트, 루피 조절, 아이템 검색 및 추가, 무제한 탄약, 게임 버전 1.0.0의 검 즉시 충전을 사용할 수 있습니다. 2단 점프는 로크의 깃털(*Roc's Feather*)로 점프한 뒤 화면의 **Jump**를 탭하거나 컨트롤러의 **ZL**을 누르세요. *Moon Jump*는 **Jump**나 **ZL**을 길게 누르면 깃털이 없어도 상승합니다.

## 조작과 메뉴

- **설정 → 터치 → 화면**에서 **Opacity**로 터치 조작 버튼을 15%~100%, **Menu opacity**로 게임 내 메뉴를 50%~100% 범위에서 조절하세요. 값이 낮을수록 게임 화면이 더 잘 보입니다.
- 화면 위쪽의 연필로 버튼을 옮기고 크기를 바꿀 수 있습니다. 방향 조작은 설정에서 선택한 아날로그 또는 디지털 모드를 유지합니다.
- 게임을 불러온 상태에서 **치트 → 세이브 편집**을 열면 현재 세이브를 편집할 수 있습니다. 순간이동은 계속 **워프**에 있습니다.
- Android 버전 0.2.6은 원래 캠페인을 시작합니다. 이전 Randomizer 세이브는 따로 보관되며 이 버전에서는 열 수 없습니다.

## 빌드와 배포

Windows에서 스크립트는 공개 아트를 사용한 서명된 APK를 `dist/`에 생성합니다. 빌드가 끝나면 중간 파일을 정리하고 새로 생성한 APK만 폴더에 남깁니다. 개인용 빌드를 만들려면 `AWAKENOWLINK_ART_DIR`에 로컬 아트 폴더를 명시적으로 지정하세요. 이 APK에는 `-personal-arm64.apk` 접미사가 붙습니다. [Android 빌드 가이드](../android.md)와 [프로젝트의 오리지널 아트](../../android/artwork)를 참고하세요.

`vMAJOR.MINOR.PATCH` 형식의 태그를 푸시하면 서명된 APK의 빌드, 검증, 배포가 시작됩니다. 자격 증명은 저장소의 Secrets에 보관됩니다. 업데이트에는 같은 서명 인증서를 계속 사용해야 합니다.

## 크레딧과 라이선스

Awakenowlink 개발: [Antonio Rafael (Ald3b4r4n)](https://github.com/Ald3b4r4n)

MIT 라이선스로 배포되는 Peiikai의 [LAS Recomp](https://github.com/peiikai/LASRecomp)를 기반으로 합니다. <!-- old-name-ok -->

[전체 크레딧](../../CREDITS.md), [라이선스](../../LICENSE), [타사 고지](../../THIRD-PARTY-NOTICES.txt)를 확인하세요.
